#include "smartConnectController.h"

#include "core/utils/containers/containerUtils.h"
#include "core/utils/protocolFallback.h"
#include "logger.h"

namespace
{
    Logger logger("SmartConnect");

    constexpr int kTickMs = 1000;
    QString protocolName(DockerContainer container)
    {
        const auto names = ContainerUtils::containerHumanNames();
        const QString name = names.value(container);
        return name.isEmpty() ? QStringLiteral("VPN") : name;
    }
}

SmartConnectController::SmartConnectController(ConnectionController *connectionController, ServersController *serversController,
                                               SecureAppSettingsRepository *settings, QObject *parent)
    : QObject(parent), m_connection(connectionController), m_servers(serversController), m_settings(settings)
{
    m_clock.start();
    m_tick.setInterval(kTickMs);

    connect(&m_tick, &QTimer::timeout, this, &SmartConnectController::onTick);
    connect(m_connection, &ConnectionController::connectionStateChanged, this, &SmartConnectController::onStateChanged);
    connect(m_connection, &ConnectionController::bytesChanged, this, &SmartConnectController::onBytes);
    connect(m_connection, &ConnectionController::closeConnectionRequested, this, &SmartConnectController::onCloseRequested);
}

qint64 SmartConnectController::nowMs() const
{
    return m_testClock ? m_testClock() : m_clock.elapsed();
}

void SmartConnectController::setClockForTesting(std::function<qint64()> clock)
{
    m_testClock = std::move(clock);
}

// A tunnel that is still "connecting" after connectTimeoutMs is treated as blocked.
// A fallback protocol that stays connected for stableMs is kept as the new default.
void SmartConnectController::setTimingForTesting(qint64 connectTimeoutMs, qint64 stableMs)
{
    m_connectTimeoutMs = connectTimeoutMs;
    m_stableMs = stableMs;
}

DockerContainer SmartConnectController::activeContainer() const
{
    const DockerContainer override = m_connection->containerOverride();
    if (override != DockerContainer::None) {
        return override;
    }
    return m_servers->getDefaultContainer(m_serverId);
}

void SmartConnectController::resetEpisode()
{
    m_tried.clear();
    m_sameProtocolRetries = 0;
    m_reopenPending = false;
    m_reopening = false;
    m_reopenSawProgress = false;
    m_gaveUp = false;
    m_rememberDone = false;
    m_connection->setContainerOverride(DockerContainer::None);
}

void SmartConnectController::onCloseRequested()
{
    // The user pressed disconnect (our own close is flagged). That ends the episode.
    if (!m_closingByUs) {
        resetEpisode();
    }
}

void SmartConnectController::onStateChanged(Vpn::ConnectionState state)
{
    m_state = state;
    const qint64 now = nowMs();

    switch (state) {
    case Vpn::ConnectionState::Connecting:
        if (m_connectingSinceMs < 0) {
            m_connectingSinceMs = now;
        }
        if (m_reopening) {
            m_reopenSawProgress = true;
        }
        if (!m_reopening && !m_reopenPending) {
            m_serverId = m_servers->getDefaultServerId();
        }
        m_tick.start();
        break;

    case Vpn::ConnectionState::Connected:
        m_connectingSinceMs = -1;
        m_connectedSinceMs = now;
        m_health.reset(now);
        if (m_reopening) {
            m_reopening = false;
            m_reopenSawProgress = false;
        }
        m_tick.start();
        break;

    case Vpn::ConnectionState::Disconnected:
        m_tick.stop();
        m_connectingSinceMs = -1;
        m_connectedSinceMs = -1;
        if (m_reopenPending) {
            // We closed the tunnel on purpose. Bring it back with the next protocol.
            m_reopenPending = false;
            m_reopening = true;
            m_reopenSawProgress = false;
            const ErrorCode error = m_connection->openConnection(m_serverId);
            if (error != ErrorCode::NoError) {
                logger.error() << "Could not reopen the connection with another protocol";
                resetEpisode();
            }
        } else if (!m_reopening || m_reopenSawProgress) {
            // A normal end of the connection, or the new attempt dropped again.
            resetEpisode();
        }
        break;

    case Vpn::ConnectionState::Error:
    case Vpn::ConnectionState::Unknown:
        m_tick.stop();
        m_connectingSinceMs = -1;
        m_connectedSinceMs = -1;
        resetEpisode();
        break;

    default:
        break;
    }
}

void SmartConnectController::onBytes(quint64 receivedBytes, quint64 sentBytes)
{
    if (m_state == Vpn::ConnectionState::Connected) {
        m_health.addSample(nowMs(), receivedBytes, sentBytes);
    }
}

void SmartConnectController::onTick()
{
    if (m_gaveUp || m_reopenPending || m_serverId.isEmpty() || !m_settings->isAutoHealEnabled()) {
        return;
    }

    const qint64 now = nowMs();

    if (m_state == Vpn::ConnectionState::Connecting) {
        if (m_connectingSinceMs >= 0 && now - m_connectingSinceMs >= m_connectTimeoutMs) {
            logger.info() << "Connection did not come up in time";
            m_connectingSinceMs = now;
            escalate(false);
        }
        return;
    }

    if (m_state != Vpn::ConnectionState::Connected) {
        return;
    }

    const ConnectionHealth::Verdict verdict = m_health.evaluate(now);

    if (verdict == ConnectionHealth::Verdict::Stalled) {
        logger.info() << "Tunnel is connected but no data comes back";
        escalate(true);
        return;
    }

    if (!m_rememberDone && m_connectedSinceMs >= 0 && now - m_connectedSinceMs >= m_stableMs) {
        rememberWorkingProtocol();
    }
}

void SmartConnectController::rememberWorkingProtocol()
{
    m_rememberDone = true;

    const DockerContainer override = m_connection->containerOverride();
    if (override == DockerContainer::None || m_serverId.isEmpty()) {
        return;
    }

    m_servers->setDefaultContainer(m_serverId, override);
    m_connection->setContainerOverride(DockerContainer::None);
    m_tried.clear();
    m_sameProtocolRetries = 0;
    emit notice(tr("Connected with %1. It is now the default protocol for this server.").arg(protocolName(override)));
}

void SmartConnectController::escalate(bool afterStall)
{
    const qint64 now = nowMs();

    if (afterStall && m_sameProtocolRetries < 1) {
        ++m_sameProtocolRetries;
        emit notice(tr("The connection stopped passing data. Reconnecting..."));
        m_health.reset(now);
        m_connection->reconnect();
        return;
    }

    if (!m_settings->isAutoSwitchProtocolEnabled()) {
        m_gaveUp = true;
        emit notice(tr("The connection is not passing data. Try another protocol."));
        return;
    }

    const DockerContainer active = activeContainer();
    if (!m_tried.contains(active)) {
        m_tried.append(active);
    }

    const DockerContainer next =
            ProtocolFallback::nextCandidate(m_connection->installedVpnContainers(m_serverId), m_tried, active);
    if (next == DockerContainer::None) {
        m_gaveUp = true;
        emit notice(tr("The connection is not passing data, and this server has no other protocol to try."));
        return;
    }

    logger.info() << "Switching protocol";
    m_connection->setContainerOverride(next);
    m_reopenPending = true;
    m_reopening = false;
    m_sameProtocolRetries = 0;
    m_connectingSinceMs = -1;
    emit notice(tr("This protocol is not working here. Switching to %1...").arg(protocolName(next)));

    m_closingByUs = true;
    m_connection->closeConnection();
    m_closingByUs = false;
}

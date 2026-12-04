#include "connectionUiController.h"

#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS) || defined(MACOS_NE)
    #include <QGuiApplication>
#else
    #include <QApplication>
#endif

#include "amneziaApplication.h"
#include "core/controllers/serversController.h"
#include "core/models/containerConfig.h"
#include "core/controllers/smartConnectController.h"
#include "core/utils/containerEnum.h"
#include "core/utils/trafficFormat.h"

ConnectionUiController::ConnectionUiController(ConnectionController* connectionController,
                                                ServersController* serversController,
                                                QObject *parent)
    : QObject(parent),
      m_connectionController(connectionController),
      m_serversController(serversController)
{
    connect(m_connectionController, &ConnectionController::connectionStateChanged, this, &ConnectionUiController::onConnectionStateChanged);

    connect(this, &ConnectionUiController::connectButtonClicked, this, &ConnectionUiController::toggleConnection, Qt::QueuedConnection);
    connect(m_connectionController, &ConnectionController::bytesChanged, this, &ConnectionUiController::onBytesChanged);

    m_clockTimer.setInterval(1000);
    connect(&m_clockTimer, &QTimer::timeout, this, &ConnectionUiController::updateConnectedTime);

    m_state = Vpn::ConnectionState::Disconnected;
    m_connectedTimeText = trafficFormat::duration(0);
}

void ConnectionUiController::setSmartConnectController(SmartConnectController *smartConnectController)
{
    if (smartConnectController) {
        connect(smartConnectController, &SmartConnectController::notice, this, &ConnectionUiController::smartConnectNotice);
    }
}

bool ConnectionUiController::hasTrafficStats() const
{
    return m_hasTrafficStats;
}

QString ConnectionUiController::downloadSpeedText() const
{
    return trafficFormat::speed(m_downloadSpeed);
}

QString ConnectionUiController::uploadSpeedText() const
{
    return trafficFormat::speed(m_uploadSpeed);
}

QString ConnectionUiController::downloadTotalText() const
{
    return trafficFormat::bytes(m_downloadTotal);
}

QString ConnectionUiController::uploadTotalText() const
{
    return trafficFormat::bytes(m_uploadTotal);
}

QString ConnectionUiController::connectedTimeText() const
{
    return m_connectedTimeText;
}

void ConnectionUiController::resetTraffic()
{
    m_clockTimer.stop();
    m_sessionRunning = false;
    m_hasTrafficStats = false;
    m_downloadSpeed = 0.0;
    m_uploadSpeed = 0.0;
    m_downloadTotal = 0;
    m_uploadTotal = 0;
    m_connectedTimeText = trafficFormat::duration(0);
    emit trafficChanged();
}

void ConnectionUiController::updateConnectedTime()
{
    if (!m_sessionRunning) {
        return;
    }
    m_connectedTimeText = trafficFormat::duration(m_sessionClock.elapsed() / 1000);
    emit trafficChanged();
}

void ConnectionUiController::onBytesChanged(quint64 receivedBytes, quint64 sentBytes)
{
    if (!m_sessionRunning) {
        return;
    }

    m_hasTrafficStats = true;

    // The counters report what moved since the previous update, so the speed is that amount
    // divided by the time between the two updates. Smoothing keeps the numbers from jumping.
    double seconds = m_sampleClock.isValid() ? m_sampleClock.restart() / 1000.0 : 1.0;
    if (seconds < 0.2) {
        seconds = 0.2;
    }
    m_sampleClock.start();

    const double down = static_cast<double>(receivedBytes) / seconds;
    const double up = static_cast<double>(sentBytes) / seconds;
    m_downloadSpeed = m_downloadSpeed * 0.4 + down * 0.6;
    m_uploadSpeed = m_uploadSpeed * 0.4 + up * 0.6;
    m_downloadTotal += receivedBytes;
    m_uploadTotal += sentBytes;
    emit trafficChanged();
}

void ConnectionUiController::setUpdateController(UpdateController *updateController)
{
    m_updateController = updateController;
}

void ConnectionUiController::openConnection()
{
    if (m_updateController && m_updateController->isConnectionBlocked()) {
        emit updateRequired();
        return;
    }

    const QString serverId = m_serversController->getDefaultServerId();
    if (serverId.isEmpty()) {
        m_connectionController->setConnectionState(Vpn::ConnectionState::Disconnected);
        return;
    }

    ErrorCode errorCode = m_connectionController->openConnection(serverId);

    if (errorCode != ErrorCode::NoError) {
        notifyConnectionBlocked(errorCode);
        return;
    }
}

void ConnectionUiController::closeConnection()
{
    m_connectionController->closeConnection();
}

ErrorCode ConnectionUiController::getLastConnectionError()
{
    return m_connectionController->lastConnectionError();
}

void ConnectionUiController::onConnectionStateChanged(Vpn::ConnectionState state)
{
    m_state = state;

    m_isConnected = false;
    m_connectionStateText = tr("Connecting...");
    switch (state) {
    case Vpn::ConnectionState::Connected: {
        amnApp->networkManager()->clearConnectionCache();

        m_isConnectionInProgress = false;
        m_isConnected = true;
        m_connectionStateText = tr("Connected");
        if (!m_sessionRunning) {
            m_sessionRunning = true;
            m_sessionClock.start();
            m_sampleClock.invalidate();
            m_hasTrafficStats = false;
            m_downloadSpeed = 0.0;
            m_uploadSpeed = 0.0;
            m_downloadTotal = 0;
            m_uploadTotal = 0;
            m_clockTimer.start();
            updateConnectedTime();
        }
        break;
    }
    case Vpn::ConnectionState::Connecting: {
        m_isConnectionInProgress = true;
        break;
    }
    case Vpn::ConnectionState::Reconnecting: {
        m_isConnectionInProgress = true;
        m_connectionStateText = tr("Reconnecting...");
        break;
    }
    case Vpn::ConnectionState::Disconnected: {
        m_isConnectionInProgress = false;
        m_connectionStateText = tr("Connect");
        resetTraffic();
        break;
    }
    case Vpn::ConnectionState::Disconnecting: {
        m_isConnectionInProgress = true;
        m_connectionStateText = tr("Disconnecting...");
        break;
    }
    case Vpn::ConnectionState::Preparing: {
        m_isConnectionInProgress = true;
        m_connectionStateText = tr("Preparing...");
        break;
    }
    case Vpn::ConnectionState::Error: {
        m_isConnectionInProgress = false;
        m_connectionStateText = tr("Connect");
        resetTraffic();
        emit connectionErrorOccurred(getLastConnectionError());
        break;
    }
    case Vpn::ConnectionState::Unknown: {
        m_isConnectionInProgress = false;
        m_connectionStateText = tr("Connect");
        emit connectionErrorOccurred(getLastConnectionError());
        break;
    }
    }
    emit connectionStateChanged();
}

void ConnectionUiController::onTranslationsUpdated()
{
    onConnectionStateChanged(getCurrentConnectionState());
}

Vpn::ConnectionState ConnectionUiController::getCurrentConnectionState()
{
    return m_state;
}

QString ConnectionUiController::connectionStateText() const
{
    return m_connectionStateText;
}

void ConnectionUiController::toggleConnection()
{
    if (m_state == Vpn::ConnectionState::Preparing) {
        emit preparingConfig();
        return;
    }

    if (isConnectionInProgress()) {
        closeConnection();
    } else if (isConnected()) {
        closeConnection();
    } else {
        if (m_updateController && m_updateController->isConnectionBlocked()) {
            emit updateRequired();
            return;
        }

        const QString serverId = m_serversController->getDefaultServerId();
        if (serverId.isEmpty()) {
            return;
        }

        const ErrorCode errorCode = m_connectionController->isConnectionSupported(serverId);
        if (errorCode != ErrorCode::NoError) {
            notifyConnectionBlocked(errorCode);
            return;
        }

        emit prepareConfig();
    }
}

void ConnectionUiController::notifyConnectionBlocked(ErrorCode errorCode)
{
    if (errorCode == ErrorCode::LegacyApiV1NotSupportedError) {
        emit unsupportedConnectDrawerRequested();
        return;
    }

    if (errorCode == ErrorCode::NoInstalledContainersError) {
        emit noInstalledContainers();
        return;
    }

    emit connectionErrorOccurred(errorCode);
}

bool ConnectionUiController::isConnectionInProgress() const
{
    return m_isConnectionInProgress;
}

bool ConnectionUiController::isConnected() const
{
    return m_isConnected;
}

bool ConnectionUiController::isRevokeBlockedDuringActiveConnection(const QString &serverId, int containerIndex,
                                                                   const QString &clientId) const
{
    if (clientId.isEmpty() || (!isConnected() && !isConnectionInProgress())) {
        return false;
    }

    if (m_serversController->getDefaultServerId() != serverId) {
        return false;
    }

    if (static_cast<int>(m_serversController->getDefaultContainer(serverId)) != containerIndex) {
        return false;
    }

    const auto adminConfig = m_serversController->selfHostedAdminConfig(serverId);
    if (!adminConfig.has_value()) {
        return false;
    }

    const QString connectionClientId =
            adminConfig->containerConfig(static_cast<DockerContainer>(containerIndex)).protocolConfig.clientId();
    if (connectionClientId.isEmpty()) {
        return false;
    }

    return connectionClientId == clientId || connectionClientId.contains(clientId);
}

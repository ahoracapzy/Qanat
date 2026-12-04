#ifndef SMARTCONNECTCONTROLLER_H
#define SMARTCONNECTCONTROLLER_H

#include <QElapsedTimer>
#include <functional>
#include <QList>
#include <QObject>
#include <QString>
#include <QTimer>

#include "core/controllers/connectionController.h"
#include "core/controllers/serversController.h"
#include "core/protocols/vpnProtocol.h"
#include "core/repositories/secureAppSettingsRepository.h"
#include "core/utils/connectionHealth.h"
#include "core/utils/containerEnum.h"

using namespace amnezia;

// Keeps a connection alive on networks where censors make tunnels fail on purpose.
//
//  1. Stalled tunnel: connected, but nothing comes back. Restart the tunnel once.
//  2. Still stalled, or the tunnel never connects: switch to another protocol that is
//     already installed on the same server (see ProtocolFallback for the order).
//  3. If the new protocol stays up, remember it as the default for this server.
//
// It only acts for self-hosted servers when switching protocols, never touches the server
// itself, and every protocol is tried at most once per episode, so it can not loop.
class SmartConnectController : public QObject
{
    Q_OBJECT

public:
    SmartConnectController(ConnectionController *connectionController, ServersController *serversController,
                           SecureAppSettingsRepository *settings, QObject *parent = nullptr);

    // Test hooks. Production code never calls these.
    void setClockForTesting(std::function<qint64()> clock);
    void setTimingForTesting(qint64 connectTimeoutMs, qint64 stableMs);

signals:
    // A short message for the user ("Switching to XRay..."). Safe to show as a toast.
    void notice(const QString &message);

private slots:
    void onStateChanged(Vpn::ConnectionState state);
    void onBytes(quint64 receivedBytes, quint64 sentBytes);
    void onTick();
    void onCloseRequested();

private:
    qint64 nowMs() const;
    DockerContainer activeContainer() const;
    void resetEpisode();
    void escalate(bool afterStall);
    void rememberWorkingProtocol();

    ConnectionController *m_connection;
    ServersController *m_servers;
    SecureAppSettingsRepository *m_settings;

    ConnectionHealth m_health;
    QTimer m_tick;
    QElapsedTimer m_clock;

    Vpn::ConnectionState m_state = Vpn::ConnectionState::Disconnected;
    QString m_serverId;
    QList<DockerContainer> m_tried;
    int m_sameProtocolRetries = 0;

    bool m_reopenPending = false;   // we closed the tunnel and will reopen it with another protocol
    bool m_reopening = false;       // the reopened tunnel is coming up
    bool m_reopenSawProgress = false;
    bool m_closingByUs = false;
    bool m_gaveUp = false;

    qint64 m_connectingSinceMs = -1;
    qint64 m_connectedSinceMs = -1;
    bool m_rememberDone = false;

    std::function<qint64()> m_testClock;
    qint64 m_connectTimeoutMs = 30000;
    qint64 m_stableMs = 45000;
};

#endif // SMARTCONNECTCONTROLLER_H

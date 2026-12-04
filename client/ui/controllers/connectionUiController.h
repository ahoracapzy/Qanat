#ifndef CONNECTIONUICONTROLLER_H
#define CONNECTIONUICONTROLLER_H

#include <QElapsedTimer>
#include <QObject>
#include <QTimer>

#include "core/controllers/connectionController.h"
#include "core/utils/errorCodes.h"
#include "core/utils/routeModes.h"
#include "core/utils/commonStructs.h"
#include "core/protocols/vpnProtocol.h"
#include "core/controllers/serversController.h"
#include "core/controllers/updateController.h"

class SmartConnectController;

class ConnectionUiController : public QObject
{
    Q_OBJECT

public:
    Q_PROPERTY(bool isConnected READ isConnected NOTIFY connectionStateChanged)
    Q_PROPERTY(bool isConnectionInProgress READ isConnectionInProgress NOTIFY connectionStateChanged)
    Q_PROPERTY(QString connectionStateText READ connectionStateText NOTIFY connectionStateChanged)

    // Live traffic panel on the home screen
    // False for protocols that do not report traffic (XRay): the panel then shows only the time.
    Q_PROPERTY(bool hasTrafficStats READ hasTrafficStats NOTIFY trafficChanged)
    Q_PROPERTY(QString downloadSpeedText READ downloadSpeedText NOTIFY trafficChanged)
    Q_PROPERTY(QString uploadSpeedText READ uploadSpeedText NOTIFY trafficChanged)
    Q_PROPERTY(QString downloadTotalText READ downloadTotalText NOTIFY trafficChanged)
    Q_PROPERTY(QString uploadTotalText READ uploadTotalText NOTIFY trafficChanged)
    Q_PROPERTY(QString connectedTimeText READ connectedTimeText NOTIFY trafficChanged)

    explicit ConnectionUiController(ConnectionController* connectionController,
                                    ServersController* serversController,
                                    QObject *parent = nullptr);

    ~ConnectionUiController() = default;

    bool isConnected() const;
    bool isConnectionInProgress() const;
    QString connectionStateText() const;

    bool hasTrafficStats() const;
    QString downloadSpeedText() const;
    QString uploadSpeedText() const;
    QString downloadTotalText() const;
    QString uploadTotalText() const;
    QString connectedTimeText() const;

    void setUpdateController(UpdateController *updateController);
    void setSmartConnectController(SmartConnectController *smartConnectController);

public slots:
    void toggleConnection();

    void openConnection();
    void closeConnection();

    bool isRevokeBlockedDuringActiveConnection(const QString &serverId, int containerIndex, const QString &clientId) const;

    ErrorCode getLastConnectionError();
    void onConnectionStateChanged(Vpn::ConnectionState state);

    void onTranslationsUpdated();

    void onBytesChanged(quint64 receivedBytes, quint64 sentBytes);

signals:
    void connectionStateChanged();
    void trafficChanged();

    // Short status messages from the smart connection logic, for a toast.
    void smartConnectNotice(const QString &message);

    void connectionErrorOccurred(ErrorCode errorCode);

    void connectButtonClicked();
    void preparingConfig();
    void prepareConfig();
    void unsupportedConnectDrawerRequested();
    void noInstalledContainers();
    void updateRequired();

private:
    Vpn::ConnectionState getCurrentConnectionState();
    void notifyConnectionBlocked(ErrorCode errorCode);

    ConnectionController* m_connectionController;
    ServersController* m_serversController;
    UpdateController* m_updateController = nullptr;

    bool m_isConnected = false;
    bool m_isConnectionInProgress = false;
    QString m_connectionStateText = tr("Connect");

    Vpn::ConnectionState m_state;

    void resetTraffic();
    void updateConnectedTime();

    QTimer m_clockTimer;
    QElapsedTimer m_sessionClock;
    QElapsedTimer m_sampleClock;
    bool m_sessionRunning = false;
    bool m_hasTrafficStats = false;
    double m_downloadSpeed = 0.0; // bytes per second, smoothed
    double m_uploadSpeed = 0.0;
    quint64 m_downloadTotal = 0;
    quint64 m_uploadTotal = 0;
    QString m_connectedTimeText;
};

#endif

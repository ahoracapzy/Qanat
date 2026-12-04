#pragma once
#include <QList>
#include <QObject>
#include <QStringList>
#include "core/protocols/vpnProtocol.h"
#include "core/utils/containerEnum.h"
#include "core/utils/errorCodes.h"

class ConnectionController : public QObject {
    Q_OBJECT
public:
    using DockerContainer = amnezia::DockerContainer;
    QList<DockerContainer> installed;
    DockerContainer overrideContainer = DockerContainer::None;
    amnezia::ErrorCode openResult = amnezia::ErrorCode::NoError;
    QStringList calls; // what the controller under test asked us to do

    amnezia::ErrorCode openConnection(const QString &serverId) {
        calls << QStringLiteral("open:%1:%2").arg(serverId).arg(int(overrideContainer));
        return openResult;
    }
    void closeConnection() { calls << "close"; emit closeConnectionRequested(); }
    // The real VpnConnection::reconnectToVpn() moves to Reconnecting at once and later back to Connected.
    void reconnect() { calls << "reconnect"; emit connectionStateChanged(Vpn::ConnectionState::Reconnecting); }
    void setContainerOverride(DockerContainer c) { overrideContainer = c; }
    DockerContainer containerOverride() const { return overrideContainer; }
    QList<DockerContainer> installedVpnContainers(const QString &) const { return installed; }
signals:
    void connectionStateChanged(Vpn::ConnectionState state);
    void bytesChanged(quint64 receivedBytes, quint64 sentBytes);
    void closeConnectionRequested();
};

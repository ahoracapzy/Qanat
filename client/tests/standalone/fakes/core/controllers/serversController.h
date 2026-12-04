#pragma once
#include <QMap>
#include <QString>
#include "core/utils/containerEnum.h"
class ServersController {
public:
    QString defaultServer = "srv1";
    QMap<QString, amnezia::DockerContainer> defaults{ { "srv1", amnezia::DockerContainer::Awg2 } };
    QStringList log;
    QString getDefaultServerId() const { return defaultServer; }
    amnezia::DockerContainer getDefaultContainer(const QString &id) const { return defaults.value(id, amnezia::DockerContainer::None); }
    void setDefaultContainer(const QString &id, amnezia::DockerContainer c) { defaults[id] = c; log << "persist:" + QString::number(int(c)); }
};

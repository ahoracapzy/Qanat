#pragma once
#include <QMap>
#include <QString>
#include "core/utils/containerEnum.h"
class ContainerUtils {
public:
    static QMap<amnezia::DockerContainer, QString> containerHumanNames() {
        return { { amnezia::DockerContainer::Awg2, "AmneziaWG" }, { amnezia::DockerContainer::Xray, "XRay" },
                 { amnezia::DockerContainer::OpenVpn, "OpenVPN" }, { amnezia::DockerContainer::Awg, "AmneziaWG legacy" } };
    }
};

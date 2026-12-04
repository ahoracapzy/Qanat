#include "protocolFallback.h"

namespace ProtocolFallback
{
    Family familyOf(DockerContainer container)
    {
        switch (container) {
        case DockerContainer::Awg:
        case DockerContainer::Awg2:
        case DockerContainer::WireGuard:
        case DockerContainer::Ipsec:
            return Family::Udp;
        case DockerContainer::Xray:
        case DockerContainer::SSXray:
            return Family::TcpTls;
        case DockerContainer::OpenVpn:
        case DockerContainer::Cloak:
        case DockerContainer::ShadowSocks:
            return Family::TcpOther;
        default:
            return Family::Unknown;
        }
    }

    int resilienceRank(DockerContainer container)
    {
        switch (container) {
        case DockerContainer::Xray: return 10;
        case DockerContainer::SSXray: return 20;
        case DockerContainer::Awg2: return 30;
        case DockerContainer::Awg: return 40;
        case DockerContainer::Cloak: return 50;
        case DockerContainer::ShadowSocks: return 60;
        case DockerContainer::OpenVpn: return 70;
        case DockerContainer::WireGuard: return 80;
        case DockerContainer::Ipsec: return 90;
        default: return -1;
        }
    }

    DockerContainer nextCandidate(const QList<DockerContainer> &installed,
                                  const QList<DockerContainer> &alreadyTried,
                                  DockerContainer lastFailed)
    {
        const Family failedFamily = familyOf(lastFailed);

        auto familyWasTried = [&](Family family) {
            for (DockerContainer tried : alreadyTried) {
                if (familyOf(tried) == family) {
                    return true;
                }
            }
            return familyOf(lastFailed) == family;
        };

        // Lower tier is better:
        //   0 - a family that has not failed on this network yet
        //   1 - a family that failed earlier, but is not the one that just failed
        //   2 - the same family that just failed
        auto tierOf = [&](DockerContainer candidate) {
            const Family family = familyOf(candidate);
            if (!familyWasTried(family)) {
                return 0;
            }
            return (failedFamily != Family::Unknown && family == failedFamily) ? 2 : 1;
        };

        DockerContainer best = DockerContainer::None;
        int bestTier = 0;
        for (DockerContainer candidate : installed) {
            if (resilienceRank(candidate) < 0 || alreadyTried.contains(candidate) || candidate == lastFailed) {
                continue;
            }
            const int tier = tierOf(candidate);
            if (best == DockerContainer::None || tier < bestTier
                || (tier == bestTier && resilienceRank(candidate) < resilienceRank(best))) {
                best = candidate;
                bestTier = tier;
            }
        }
        return best;
    }
}

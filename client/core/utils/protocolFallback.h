#ifndef PROTOCOLFALLBACK_H
#define PROTOCOLFALLBACK_H

#include <QList>

#include "core/utils/containerEnum.h"

// Chooses which already-installed protocol to try next when the current one stopped
// working on this network.
//
// Why: censors block by protocol family and they do it per ISP and per week, so no
// single protocol is the right answer everywhere. If a UDP tunnel (AmneziaWG,
// WireGuard) is silently dropped, trying another UDP tunnel usually fails the same
// way. A TCP tunnel that looks like ordinary TLS (XRay with REALITY) fails for
// different reasons, so it is the best next attempt, and the other way around.
//
// The rule is deliberately simple and has no hidden state, so it can be tested:
//   1. never repeat a protocol that already failed in this episode;
//   2. prefer a family that has not failed yet on this network, then a family that is
//      different from the one that just failed, and only last the same family;
//   3. inside the same preference, take the one that is harder to detect (lower rank).
namespace ProtocolFallback
{
    using amnezia::DockerContainer;

    enum class Family
    {
        Udp,      // AmneziaWG, WireGuard, IPsec
        TcpTls,   // XRay (VLESS + REALITY and friends)
        TcpOther, // OpenVPN, Cloak, Shadowsocks
        Unknown   // not a VPN protocol, never used as a fallback
    };

    Family familyOf(DockerContainer container);

    // Lower is harder to detect and tried earlier. Returns -1 for non-VPN containers.
    int resilienceRank(DockerContainer container);

    // Returns DockerContainer::None when nothing is left to try.
    DockerContainer nextCandidate(const QList<DockerContainer> &installed,
                                  const QList<DockerContainer> &alreadyTried,
                                  DockerContainer lastFailed);
}

#endif // PROTOCOLFALLBACK_H

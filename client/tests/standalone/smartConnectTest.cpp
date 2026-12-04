// Standalone test for the stall detector and the protocol fallback planner.
// No test framework needed. Build and run with:  client/tests/standalone/run.sh
#include <cstdio>
#include <cstdlib>
#include <string>

#include "core/utils/connectionHealth.h"
#include "core/utils/protocolFallback.h"
#include "core/utils/trafficFormat.h"

using amnezia::DockerContainer;
using V = ConnectionHealth::Verdict;

static int g_failed = 0;
static int g_checks = 0;

#define CHECK(cond)                                                                      \
    do {                                                                                 \
        ++g_checks;                                                                      \
        if (!(cond)) {                                                                   \
            ++g_failed;                                                                  \
            std::printf("FAIL line %d: %s\n", __LINE__, #cond);                          \
        }                                                                                \
    } while (0)

static const char *name(V v)
{
    return v == V::Waiting ? "Waiting" : (v == V::Healthy ? "Healthy" : "Stalled");
}

// Feed one sample per second from t0 for `seconds` seconds, return the first time (ms)
// the verdict became Stalled, or -1.
static long long firstStallMs(ConnectionHealth &h, long long t0, int seconds, unsigned long long rx, unsigned long long tx)
{
    for (int s = 1; s <= seconds; ++s) {
        const long long now = t0 + s * 1000LL;
        h.addSample(now, rx, tx);
        if (h.evaluate(now) == V::Stalled) {
            return now;
        }
    }
    return -1;
}

static void testHealthyTraffic()
{
    ConnectionHealth h;
    h.reset(0);
    CHECK(firstStallMs(h, 0, 600, 50000, 8000) == -1);
    CHECK(h.evaluate(600000) == V::Healthy);
}

static void testGracePeriod()
{
    ConnectionHealth h;
    h.reset(0);
    // Dead from the very first second, but inside the grace period nothing may fire.
    for (int s = 1; s <= 19; ++s) {
        h.addSample(s * 1000LL, 0, 5000);
        CHECK(h.evaluate(s * 1000LL) == V::Waiting);
    }
}

static void testActiveStall()
{
    ConnectionHealth h;
    h.reset(0);
    // 10 healthy seconds, then the server goes silent while we keep sending 3 KB/s.
    CHECK(firstStallMs(h, 0, 30, 20000, 3000) == -1);
    const long long start = 30000;
    const long long hit = firstStallMs(h, start, 60, 0, 3000);
    CHECK(hit != -1);
    // Must fire after the 15 s active window, and not much later than that.
    CHECK(hit - start >= 15000);
    CHECK(hit - start <= 16000);
}

static void testRecoveryAfterStall()
{
    ConnectionHealth h;
    h.reset(0);
    firstStallMs(h, 0, 30, 20000, 3000);
    CHECK(firstStallMs(h, 30000, 20, 0, 3000) != -1);
    h.addSample(51000, 4000, 3000);
    CHECK(h.evaluate(51000) == V::Healthy);
}

static void testIdleKeepaliveIsHealthy()
{
    ConnectionHealth h;
    h.reset(0);
    // Idle laptop: one 32-byte keep-alive each way every 25 s, for 10 minutes.
    for (int s = 1; s <= 600; ++s) {
        const bool beat = (s % 25 == 0);
        h.addSample(s * 1000LL, beat ? 32 : 0, beat ? 32 : 0);
        CHECK(h.evaluate(s * 1000LL) != V::Stalled);
    }
}

static void testIdleSilentServerIsStalled()
{
    ConnectionHealth h;
    h.reset(0);
    // We still send a keep-alive every 25 s but nothing ever comes back.
    long long hit = -1;
    for (int s = 1; s <= 200; ++s) {
        h.addSample(s * 1000LL, 0, (s % 25 == 0) ? 32 : 0);
        if (hit < 0 && h.evaluate(s * 1000LL) == V::Stalled) {
            hit = s * 1000LL;
        }
    }
    CHECK(hit != -1);
    CHECK(hit >= 75000);
    CHECK(hit <= 100000);
}

static void testTotallyIdleIsNotStalled()
{
    ConnectionHealth h;
    h.reset(0);
    // Counters exist but nothing moves in either direction (no keep-alive protocol).
    CHECK(firstStallMs(h, 0, 900, 0, 0) == -1);
}

static void testNoCountersNeverStalls()
{
    ConnectionHealth h;
    h.reset(0);
    CHECK(!h.hasSamples());
    CHECK(h.evaluate(10 * 60 * 1000LL) == V::Waiting);
    CHECK(h.evaluate(24 * 3600 * 1000LL) == V::Waiting);
}

static void testSleepGapIsNotAStall()
{
    ConnectionHealth h;
    h.reset(0);
    firstStallMs(h, 0, 60, 20000, 3000);
    // Laptop sleeps for 30 minutes; after wake-up the first sample has nothing received.
    const long long wake = 60000 + 30LL * 60 * 1000;
    h.addSample(wake, 0, 3000);
    CHECK(h.evaluate(wake) == V::Waiting);
    // And it gets a full grace period again.
    h.addSample(wake + 5000, 0, 3000);
    CHECK(h.evaluate(wake + 5000) == V::Waiting);
}

static void testResetForgetsHistory()
{
    ConnectionHealth h;
    h.reset(0);
    firstStallMs(h, 0, 40, 0, 3000);
    h.reset(100000);
    CHECK(!h.hasSamples());
    CHECK(h.evaluate(100000) == V::Waiting);
}

static void testClockGoingBackwards()
{
    ConnectionHealth h;
    h.reset(0);
    h.addSample(50000, 1000, 1000);
    h.addSample(10000, 0, 5000); // clock jumped back
    CHECK(h.evaluate(10000) == V::Waiting);
}

static void testFallbackPrefersOtherFamily()
{
    QList<DockerContainer> installed = {DockerContainer::Awg2, DockerContainer::Awg, DockerContainer::Xray, DockerContainer::OpenVpn};
    // AmneziaWG (UDP) was blocked: go to the TLS-looking TCP tunnel first.
    CHECK(ProtocolFallback::nextCandidate(installed, {DockerContainer::Awg2}, DockerContainer::Awg2) == DockerContainer::Xray);
    // XRay failed too: next is the other TCP family, not another UDP one.
    CHECK(ProtocolFallback::nextCandidate(installed, {DockerContainer::Awg2, DockerContainer::Xray}, DockerContainer::Xray)
          == DockerContainer::OpenVpn);
    // OpenVPN failed: only same-family leftovers remain.
    CHECK(ProtocolFallback::nextCandidate(installed, {DockerContainer::Awg2, DockerContainer::Xray, DockerContainer::OpenVpn},
                                          DockerContainer::OpenVpn) == DockerContainer::Awg);
    // Everything tried.
    CHECK(ProtocolFallback::nextCandidate(installed,
                                          {DockerContainer::Awg2, DockerContainer::Xray, DockerContainer::OpenVpn, DockerContainer::Awg},
                                          DockerContainer::Awg) == DockerContainer::None);
}

static void testFallbackEdgeCases()
{
    // Only one protocol installed: nothing to switch to.
    CHECK(ProtocolFallback::nextCandidate({DockerContainer::Awg2}, {DockerContainer::Awg2}, DockerContainer::Awg2) == DockerContainer::None);
    // Non-VPN containers on the same server are never used.
    CHECK(ProtocolFallback::nextCandidate({DockerContainer::Awg2, DockerContainer::Dns, DockerContainer::Sftp, DockerContainer::Socks5Proxy},
                                          {DockerContainer::Awg2}, DockerContainer::Awg2) == DockerContainer::None);
    // Xray failed first, AWG2 and AWG both available: harder to detect one wins.
    CHECK(ProtocolFallback::nextCandidate({DockerContainer::Awg, DockerContainer::Awg2, DockerContainer::Xray},
                                          {DockerContainer::Xray}, DockerContainer::Xray) == DockerContainer::Awg2);
    // Plain WireGuard is the very last resort.
    CHECK(ProtocolFallback::nextCandidate({DockerContainer::WireGuard, DockerContainer::OpenVpn, DockerContainer::Awg2},
                                          {DockerContainer::Awg2}, DockerContainer::Awg2) == DockerContainer::OpenVpn);
    // Empty list and a failed protocol that is not installed anymore.
    CHECK(ProtocolFallback::nextCandidate({}, {}, DockerContainer::Awg2) == DockerContainer::None);
    CHECK(ProtocolFallback::nextCandidate({DockerContainer::Xray}, {}, DockerContainer::Awg2) == DockerContainer::Xray);
    // Unknown failed container: do not crash, pick the best by rank.
    CHECK(ProtocolFallback::nextCandidate({DockerContainer::Awg2, DockerContainer::Xray}, {}, DockerContainer::None) == DockerContainer::Xray);
}

static void testTrafficFormat()
{
    auto s = [](const QString &q) { return q.toStdString(); };
    CHECK(s(trafficFormat::bytes(0)) == "0 B");
    CHECK(s(trafficFormat::bytes(1023)) == "1023 B");
    CHECK(s(trafficFormat::bytes(1024)) == "1.00 KB");
    CHECK(s(trafficFormat::bytes(1536)) == "1.50 KB");
    CHECK(s(trafficFormat::bytes(15ULL * 1024 * 1024)) == "15.0 MB");
    CHECK(s(trafficFormat::bytes(250ULL * 1024 * 1024)) == "250 MB");
    CHECK(s(trafficFormat::bytes(5ULL * 1024 * 1024 * 1024)) == "5.00 GB");
    // Huge values stop at TB instead of running off the unit table.
    CHECK(s(trafficFormat::bytes(~0ULL)).find("TB") != std::string::npos);
    CHECK(s(trafficFormat::speed(2.5 * 1024 * 1024)) == "2.50 MB/s");
    CHECK(s(trafficFormat::speed(-5.0)) == "0 B/s");
    CHECK(s(trafficFormat::duration(0)) == "00:00:00");
    CHECK(s(trafficFormat::duration(3725)) == "01:02:05");
    CHECK(s(trafficFormat::duration(100 * 3600 + 1)) == "100:00:01");
    CHECK(s(trafficFormat::duration(-3)) == "00:00:00");
}

int main()
{
    testTrafficFormat();
    testHealthyTraffic();
    testGracePeriod();
    testActiveStall();
    testRecoveryAfterStall();
    testIdleKeepaliveIsHealthy();
    testIdleSilentServerIsStalled();
    testTotallyIdleIsNotStalled();
    testNoCountersNeverStalls();
    testSleepGapIsNotAStall();
    testResetForgetsHistory();
    testClockGoingBackwards();
    testFallbackPrefersOtherFamily();
    testFallbackEdgeCases();

    std::printf("%d checks, %d failed\n", g_checks, g_failed);
    (void)name;
    return g_failed == 0 ? 0 : 1;
}

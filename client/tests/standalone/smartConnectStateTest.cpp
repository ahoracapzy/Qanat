// Drives the REAL SmartConnectController (core/controllers/smartConnectController.cpp) with fake
// dependencies and a fake clock, to check the whole decision flow: reconnect, protocol switch,
// reopen, remembering the working protocol, user disconnects, and every "do nothing" case.
#include <QCoreApplication>
#include <QMetaObject>
#include <cstdio>

#include "core/controllers/smartConnectController.h"

using amnezia::DockerContainer;
using S = Vpn::ConnectionState;

static int g_failed = 0, g_checks = 0;
#define CHECK(cond)                                                                      \
    do {                                                                                 \
        ++g_checks;                                                                      \
        if (!(cond)) {                                                                   \
            ++g_failed;                                                                  \
            std::printf("  FAIL line %d: %s\n", __LINE__, #cond);                        \
        }                                                                                \
    } while (0)

struct Harness {
    ConnectionController conn;
    ServersController servers;
    SecureAppSettingsRepository settings;
    qint64 clock = 1000;
    SmartConnectController *ctl;
    QStringList notices;

    Harness(QList<DockerContainer> installed = { DockerContainer::Awg2, DockerContainer::Xray, DockerContainer::OpenVpn })
    {
        conn.installed = installed;
        ctl = new SmartConnectController(&conn, &servers, &settings);
        ctl->setClockForTesting([this]() { return clock; });
        ctl->setTimingForTesting(30000, 45000);
        QObject::connect(ctl, &SmartConnectController::notice, [this](const QString &m) { notices << m; });
    }
    ~Harness() { delete ctl; }

    void state(S s) { emit conn.connectionStateChanged(s); }
    void tick() { QMetaObject::invokeMethod(ctl, "onTick", Qt::DirectConnection); }
    // one second passes; the tunnel moves rx/tx bytes during it
    void second(quint64 rx, quint64 tx, bool sample = true)
    {
        clock += 1000;
        if (sample) emit conn.bytesChanged(rx, tx);
        tick();
    }
    void seconds(int n, quint64 rx, quint64 tx, bool sample = true) { for (int i = 0; i < n; ++i) second(rx, tx, sample); }
    void connectAndSettle()
    {
        state(S::Preparing);
        state(S::Connecting);
        clock += 2000;
        state(S::Connected);
    }
    // Healthy long enough to leave the grace period, then silent while we keep sending, until the
    // controller reacts (at most two minutes). Models a tunnel that a censor starts to drop.
    void stallNow()
    {
        seconds(25, 20000, 3000);
        const int before = conn.calls.size();
        for (int i = 0; i < 120 && conn.calls.size() == before; ++i) second(0, 3000);
    }
    // The tunnel after the controller's reconnect: Reconnecting is emitted by the fake, then Connected.
    void reconnectedStillDead() { state(S::Connected); }
    bool noticeContains(const char *text) const { for (const auto &n : notices) if (n.contains(text)) return true; return false; }
    int count(const QString &call) const { int c = 0; for (const auto &x : conn.calls) if (x == call) ++c; return c; }
};

static QString openCall(DockerContainer c) { return QStringLiteral("open:srv1:%1").arg(int(c)); }

static void test_healthy_session_does_nothing()
{
    std::printf("healthy session\n");
    Harness h;
    h.connectAndSettle();
    h.seconds(300, 50000, 8000);
    CHECK(h.conn.calls.isEmpty());
    CHECK(h.notices.isEmpty());
    CHECK(h.conn.overrideContainer == DockerContainer::None);
}

static void test_stall_reconnects_once()
{
    std::printf("stall -> one reconnect\n");
    Harness h;
    h.connectAndSettle();
    h.stallNow();
    CHECK(h.count("reconnect") == 1);
    CHECK(h.count("close") == 0);
    CHECK(h.noticeContains("Reconnecting"));
    h.seconds(120, 0, 3000);                 // still in Reconnecting: the controller must wait
    CHECK(h.count("close") == 0);
}

static void test_stall_twice_switches_protocol_and_reopens()
{
    std::printf("stall again -> switch to the next protocol and reopen it\n");
    Harness h;
    h.connectAndSettle();
    h.stallNow();                 // reconnect #1
    h.state(S::Reconnecting);
    h.state(S::Connected);        // came back, still dead
    h.stallNow();                 // second stall -> switch
    CHECK(h.count("close") == 1);
    CHECK(h.conn.overrideContainer == DockerContainer::Xray); // UDP failed, TLS-looking TCP is next
    CHECK(h.noticeContains("Switching to XRay"));
    CHECK(h.count(openCall(DockerContainer::Xray)) == 0);      // not before the tunnel is closed
    h.state(S::Disconnecting);
    h.state(S::Disconnected);                                  // closed -> reopen with XRay
    CHECK(h.count(openCall(DockerContainer::Xray)) == 1);
}

static void test_new_protocol_becomes_default_when_stable()
{
    std::printf("fallback protocol stays up -> saved as default\n");
    Harness h;
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    h.state(S::Disconnected);
    h.state(S::Connecting);
    h.clock += 3000;
    h.state(S::Connected);
    CHECK(h.servers.defaults.value("srv1") == DockerContainer::Awg2); // not yet
    h.seconds(30, 20000, 3000);
    CHECK(h.servers.defaults.value("srv1") == DockerContainer::Awg2); // still inside the stable time
    h.seconds(30, 20000, 3000);
    CHECK(h.servers.defaults.value("srv1") == DockerContainer::Xray);
    CHECK(h.conn.overrideContainer == DockerContainer::None);
    CHECK(h.noticeContains("default protocol"));
}

static void test_user_disconnect_ends_the_episode()
{
    std::printf("user disconnects in the middle -> everything reset, no reopen\n");
    Harness h;
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    CHECK(h.conn.overrideContainer == DockerContainer::Xray);
    h.conn.calls.clear();
    h.conn.closeConnection();     // this one is the user, not us (the flag is off)
    CHECK(h.conn.overrideContainer == DockerContainer::None);
    h.state(S::Disconnected);
    CHECK(h.count(openCall(DockerContainer::Xray)) == 0);
}

static void test_connect_timeout_switches_protocol()
{
    std::printf("tunnel never comes up -> switch after the timeout\n");
    Harness h;
    h.state(S::Preparing);
    h.state(S::Connecting);
    h.seconds(25, 0, 0, false);
    CHECK(h.conn.calls.isEmpty());          // still waiting
    h.seconds(10, 0, 0, false);
    CHECK(h.count("close") == 1);
    CHECK(h.conn.overrideContainer == DockerContainer::Xray);
    h.state(S::Disconnected);
    CHECK(h.count(openCall(DockerContainer::Xray)) == 1);
}

static void test_no_alternative_protocol()
{
    std::printf("only one protocol installed -> tell the user, never close\n");
    Harness h({ DockerContainer::Awg2 });
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    CHECK(h.count("reconnect") == 1);
    CHECK(h.count("close") == 0);
    CHECK(h.noticeContains("no other protocol"));
    const int notices = h.notices.size();
    h.seconds(120, 0, 3000);                // gave up: must stay quiet
    CHECK(h.notices.size() == notices);
    CHECK(h.count("close") == 0);
}

static void test_auto_heal_off()
{
    std::printf("auto-repair switched off -> never acts\n");
    Harness h;
    h.settings.autoHeal = false;
    h.connectAndSettle();
    h.seconds(120, 0, 3000);
    CHECK(h.conn.calls.isEmpty());
    CHECK(h.notices.isEmpty());
}

static void test_auto_switch_off()
{
    std::printf("protocol switching switched off -> reconnect only\n");
    Harness h;
    h.settings.autoSwitch = false;
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    CHECK(h.count("reconnect") == 1);
    CHECK(h.count("close") == 0);
    CHECK(h.conn.overrideContainer == DockerContainer::None);
    CHECK(h.noticeContains("Try another protocol"));
}

static void test_protocol_without_counters_is_never_judged()
{
    std::printf("protocol that reports no traffic -> never treated as stalled\n");
    Harness h;
    h.connectAndSettle();
    h.seconds(900, 0, 0, false);
    CHECK(h.conn.calls.isEmpty());
}

static void test_reopen_failure_is_handled()
{
    std::printf("reopen fails immediately -> reset, no loop\n");
    Harness h;
    h.conn.openResult = amnezia::ErrorCode::InternalError;
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    h.state(S::Disconnected);
    CHECK(h.count(openCall(DockerContainer::Xray)) == 1);
    CHECK(h.conn.overrideContainer == DockerContainer::None);
    h.state(S::Disconnected);
    CHECK(h.count(openCall(DockerContainer::Xray)) == 1);
}

static void test_error_state_resets()
{
    std::printf("error state -> episode reset\n");
    Harness h;
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    h.state(S::Error);
    CHECK(h.conn.overrideContainer == DockerContainer::None);
}

static void test_spurious_disconnect_while_reopening()
{
    std::printf("stray 'disconnected' while the new protocol starts -> ignored\n");
    Harness h;
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();
    h.state(S::Disconnected);               // real one: reopen
    h.state(S::Disconnected);               // stray one before any progress
    CHECK(h.count(openCall(DockerContainer::Xray)) == 1);
    CHECK(h.conn.overrideContainer == DockerContainer::Xray);   // episode must still be alive
    h.state(S::Connecting);
    h.state(S::Disconnected);               // the new attempt really dropped
    CHECK(h.conn.overrideContainer == DockerContainer::None);   // now the episode ends
}

static void test_every_protocol_tried_once_then_stops()
{
    std::printf("each protocol is tried once, in order, then it stops\n");
    Harness h;                               // Awg2, Xray, OpenVpn installed
    h.connectAndSettle();
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();   // Awg2 failed -> Xray
    CHECK(h.conn.overrideContainer == DockerContainer::Xray);
    h.state(S::Disconnected); h.state(S::Connecting); h.clock += 2000; h.state(S::Connected);
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();   // Xray failed -> OpenVpn
    CHECK(h.conn.overrideContainer == DockerContainer::OpenVpn);
    h.state(S::Disconnected); h.state(S::Connecting); h.clock += 2000; h.state(S::Connected);
    h.stallNow(); h.reconnectedStillDead(); h.stallNow();   // OpenVpn failed -> none left
    CHECK(h.noticeContains("no other protocol"));
    CHECK(h.count("close") == 2);
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    test_healthy_session_does_nothing();
    test_stall_reconnects_once();
    test_stall_twice_switches_protocol_and_reopens();
    test_new_protocol_becomes_default_when_stable();
    test_user_disconnect_ends_the_episode();
    test_connect_timeout_switches_protocol();
    test_no_alternative_protocol();
    test_auto_heal_off();
    test_auto_switch_off();
    test_protocol_without_counters_is_never_judged();
    test_reopen_failure_is_handled();
    test_error_state_resets();
    test_spurious_disconnect_while_reopening();
    test_every_protocol_tried_once_then_stops();
    std::printf("%d checks, %d failed\n", g_checks, g_failed);
    return g_failed == 0 ? 0 : 1;
}

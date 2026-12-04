#ifndef CONNECTIONHEALTH_H
#define CONNECTIONHEALTH_H

#include <cstdint>
#include <deque>
#include <utility>

// Detects the "connected, but nothing passes" failure that censors cause on purpose:
// the tunnel handshake succeeds (or is allowed to look fine), then the return traffic
// is dropped. From the outside the VPN shows "Connected" and the user has no internet.
//
// The detector only looks at byte counters, never at packet contents.
//   rx = bytes received from the server, tx = bytes sent to the server.
//
// A healthy tunnel receives something regularly: replies to what we send, or at least the
// small keep-alive packets that WireGuard-style protocols exchange. A stalled tunnel keeps
// sending (applications retry, keep-alives go out) while receiving nothing at all.
//
// No Qt types here on purpose: the class is plain C++17 and has its own unit test.

class ConnectionHealth
{
public:
    enum class Verdict
    {
        Waiting, // not enough information yet (just connected, or no counters available)
        Healthy,
        Stalled
    };

    struct Config
    {
        // Ignore everything right after (re)connecting: the first packets are slow.
        int graceMs = 20000;
        // We are actively sending but hear nothing back for this long -> stalled.
        int activeWindowMs = 15000;
        // "Actively sending" means at least this many bytes went out during the window.
        std::uint64_t activeTxMinBytes = 1500;
        // Even with no traffic the protocol keep-alives should produce some received
        // bytes. Total silence for this long (while we still send) -> stalled.
        int idleWindowMs = 75000;
        // A pause between two samples longer than this means the computer was asleep or
        // the app was frozen. It is not evidence of a stall, so the grace period restarts.
        int maxSampleGapMs = 10000;
    };

    ConnectionHealth();
    explicit ConnectionHealth(const Config &config);

    // Call when the tunnel becomes connected, and after every reconnect.
    void reset(std::int64_t nowMs);

    // Call for every counter update. The values are the bytes moved since the previous
    // sample (not totals). nowMs must be a monotonic clock in milliseconds.
    void addSample(std::int64_t nowMs, std::uint64_t rxBytes, std::uint64_t txBytes);

    Verdict evaluate(std::int64_t nowMs) const;

    bool hasSamples() const { return m_samplesSeen; }

private:
    void trim(std::int64_t nowMs);

    Config m_config;
    std::int64_t m_connectedMs = 0;
    std::int64_t m_lastRxMs = 0;
    std::int64_t m_lastSampleMs = 0;
    bool m_samplesSeen = false;

    // (time, tx bytes) for the recent samples. Kept only as long as the longest window.
    std::deque<std::pair<std::int64_t, std::uint64_t>> m_txHistory;
};

#endif // CONNECTIONHEALTH_H

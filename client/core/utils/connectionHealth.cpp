#include "connectionHealth.h"

#include <algorithm>

ConnectionHealth::ConnectionHealth() = default;

ConnectionHealth::ConnectionHealth(const Config &config) : m_config(config) {}

void ConnectionHealth::reset(std::int64_t nowMs)
{
    m_connectedMs = nowMs;
    m_lastRxMs = nowMs;
    m_lastSampleMs = nowMs;
    m_samplesSeen = false;
    m_txHistory.clear();
}

void ConnectionHealth::addSample(std::int64_t nowMs, std::uint64_t rxBytes, std::uint64_t txBytes)
{
    // The clock must not run backwards. If it does, start over instead of guessing.
    if (m_samplesSeen && nowMs < m_lastSampleMs) {
        reset(nowMs);
    }

    // Long pause between samples: sleep, hibernation or a frozen app. The silence that
    // follows says nothing about the tunnel, so give it a fresh grace period.
    if (m_samplesSeen && nowMs - m_lastSampleMs > m_config.maxSampleGapMs) {
        m_connectedMs = nowMs;
        m_lastRxMs = nowMs;
        m_txHistory.clear();
    }

    m_samplesSeen = true;
    m_lastSampleMs = nowMs;

    if (rxBytes > 0) {
        m_lastRxMs = nowMs;
    }
    if (txBytes > 0) {
        m_txHistory.emplace_back(nowMs, txBytes);
    }
    trim(nowMs);
}

void ConnectionHealth::trim(std::int64_t nowMs)
{
    const std::int64_t keepFrom = nowMs - std::max(m_config.activeWindowMs, m_config.idleWindowMs);
    while (!m_txHistory.empty() && m_txHistory.front().first < keepFrom) {
        m_txHistory.pop_front();
    }
}

ConnectionHealth::Verdict ConnectionHealth::evaluate(std::int64_t nowMs) const
{
    // Without counters there is nothing to judge. This is what happens for protocols
    // that do not report traffic, and it must never be treated as a stall.
    if (!m_samplesSeen) {
        return Verdict::Waiting;
    }
    if (nowMs - m_connectedMs < m_config.graceMs) {
        return Verdict::Waiting;
    }

    const std::int64_t silentMs = nowMs - std::max(m_lastRxMs, m_connectedMs);

    auto txWithin = [&](int windowMs) {
        std::uint64_t sum = 0;
        for (const auto &entry : m_txHistory) {
            if (entry.first >= nowMs - windowMs) {
                sum += entry.second;
            }
        }
        return sum;
    };

    if (silentMs >= m_config.activeWindowMs && txWithin(m_config.activeWindowMs) >= m_config.activeTxMinBytes) {
        return Verdict::Stalled;
    }
    if (silentMs >= m_config.idleWindowMs && txWithin(m_config.idleWindowMs) > 0) {
        return Verdict::Stalled;
    }
    return Verdict::Healthy;
}

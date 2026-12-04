#ifndef UPDATESECURITY_H
#define UPDATESECURITY_H

#include <string>

namespace updateSecurity
{
    constexpr long long secondsPerDay = 86400;

    struct Enforcement
    {
        bool promptToday = false;
        bool blocked = false;
        int daysLeft = 0;
    };

    bool verifyEd25519(const std::string &message, const std::string &signatureBase64, const std::string &publicKeyBase64);

    int compareVersions(const std::string &left, const std::string &right);

    bool isHttpsUrl(const std::string &url);

    Enforcement evaluateEnforcement(long long nowSeconds, long long firstSeenSeconds, int graceDays, long long lastPromptDay,
                                    bool required);
}

#endif // UPDATESECURITY_H

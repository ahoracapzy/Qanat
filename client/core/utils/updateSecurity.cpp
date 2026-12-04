#include "updateSecurity.h"

#include <openssl/evp.h>

#include <algorithm>
#include <cstdlib>
#include <memory>
#include <vector>

namespace
{
    constexpr size_t ed25519KeySize = 32;
    constexpr size_t ed25519SignatureSize = 64;

    bool decodeBase64(const std::string &input, std::vector<unsigned char> &output)
    {
        static const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

        output.clear();
        unsigned int buffer = 0;
        int bits = 0;
        size_t padding = 0;

        for (char c : input) {
            if (c == '\r' || c == '\n' || c == ' ' || c == '\t') {
                continue;
            }
            if (c == '=') {
                ++padding;
                continue;
            }
            if (padding > 0) {
                return false;
            }
            const size_t index = alphabet.find(c);
            if (index == std::string::npos) {
                return false;
            }
            buffer = (buffer << 6) | static_cast<unsigned int>(index);
            bits += 6;
            if (bits >= 8) {
                bits -= 8;
                output.push_back(static_cast<unsigned char>((buffer >> bits) & 0xFF));
            }
        }
        return padding <= 2;
    }

    std::vector<long long> splitVersion(const std::string &version)
    {
        std::vector<long long> parts;
        size_t start = 0;
        while (start <= version.size()) {
            const size_t end = version.find('.', start);
            const std::string token = version.substr(start, end == std::string::npos ? std::string::npos : end - start);
            parts.push_back(token.empty() ? 0 : std::atoll(token.c_str()));
            if (end == std::string::npos) {
                break;
            }
            start = end + 1;
        }
        return parts;
    }
}

namespace updateSecurity
{
    bool verifyEd25519(const std::string &message, const std::string &signatureBase64, const std::string &publicKeyBase64)
    {
        std::vector<unsigned char> publicKey;
        std::vector<unsigned char> signature;
        if (!decodeBase64(publicKeyBase64, publicKey) || publicKey.size() != ed25519KeySize) {
            return false;
        }
        if (!decodeBase64(signatureBase64, signature) || signature.size() != ed25519SignatureSize) {
            return false;
        }

        std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)> key(
                EVP_PKEY_new_raw_public_key(EVP_PKEY_ED25519, nullptr, publicKey.data(), publicKey.size()), EVP_PKEY_free);
        if (!key) {
            return false;
        }

        std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(EVP_MD_CTX_new(), EVP_MD_CTX_free);
        if (!context) {
            return false;
        }

        if (EVP_DigestVerifyInit(context.get(), nullptr, nullptr, nullptr, key.get()) != 1) {
            return false;
        }

        const int result = EVP_DigestVerify(context.get(), signature.data(), signature.size(),
                                            reinterpret_cast<const unsigned char *>(message.data()), message.size());
        return result == 1;
    }

    int compareVersions(const std::string &left, const std::string &right)
    {
        const std::vector<long long> a = splitVersion(left);
        const std::vector<long long> b = splitVersion(right);
        const size_t count = std::max(a.size(), b.size());
        for (size_t i = 0; i < count; ++i) {
            const long long x = i < a.size() ? a[i] : 0;
            const long long y = i < b.size() ? b[i] : 0;
            if (x != y) {
                return x < y ? -1 : 1;
            }
        }
        return 0;
    }

    bool isHttpsUrl(const std::string &url)
    {
        static const std::string prefix = "https://";
        return url.size() > prefix.size() && url.compare(0, prefix.size(), prefix) == 0;
    }

    Enforcement evaluateEnforcement(long long nowSeconds, long long firstSeenSeconds, int graceDays, long long lastPromptDay,
                                    bool required)
    {
        Enforcement result;
        const long long deadline = firstSeenSeconds + static_cast<long long>(graceDays) * secondsPerDay;
        const long long remaining = deadline - nowSeconds;

        result.blocked = required && remaining <= 0;
        result.daysLeft = remaining > 0 ? static_cast<int>((remaining + secondsPerDay - 1) / secondsPerDay) : 0;
        result.promptToday = result.blocked || (nowSeconds / secondsPerDay) != lastPromptDay;
        return result;
    }
}

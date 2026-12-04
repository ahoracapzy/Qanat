#include "../../../client/core/utils/updateSecurity.h"

#include <fstream>
#include <iostream>
#include <sstream>

static std::string readFile(const char *path)
{
    std::ifstream in(path, std::ios::binary);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

static int failures = 0;

static void check(bool condition, const char *name)
{
    std::cout << (condition ? "PASS " : "FAIL ") << name << "\n";
    if (!condition) {
        ++failures;
    }
}

int main(int argc, char **argv)
{
    if (argc < 4) {
        std::cerr << "usage: verify_test <manifest> <sig_file> <public_key_b64>\n";
        return 2;
    }
    const std::string manifest = readFile(argv[1]);
    const std::string signature = readFile(argv[2]);
    const std::string publicKey = argv[3];

    check(updateSecurity::verifyEd25519(manifest, signature, publicKey), "valid signature accepted");

    std::string tampered = manifest;
    tampered[tampered.size() / 2] ^= 0x01;
    check(!updateSecurity::verifyEd25519(tampered, signature, publicKey), "tampered manifest rejected");

    std::string badSig = signature;
    badSig[10] = badSig[10] == 'A' ? 'B' : 'A';
    check(!updateSecurity::verifyEd25519(manifest, badSig, publicKey), "tampered signature rejected");

    check(!updateSecurity::verifyEd25519(manifest, signature, ""), "empty key rejected");
    check(!updateSecurity::verifyEd25519(manifest, "", publicKey), "empty signature rejected");

    check(updateSecurity::compareVersions("5.1.0.7", "5.1.0.6") > 0, "version newer");
    check(updateSecurity::compareVersions("5.1.0.6", "5.1.0.6") == 0, "version equal");
    check(updateSecurity::compareVersions("5.1.0.6", "5.2") < 0, "version shorter newer");
    check(updateSecurity::compareVersions("5.1.0.10", "5.1.0.9") > 0, "numeric not lexical");

    check(updateSecurity::isHttpsUrl("https://a.example/x"), "https accepted");
    check(!updateSecurity::isHttpsUrl("http://a.example/x"), "http rejected");

    const long long day = updateSecurity::secondsPerDay;
    auto day0 = updateSecurity::evaluateEnforcement(1000 * day, 1000 * day, 10, 0, true);
    check(day0.promptToday && !day0.blocked && day0.daysLeft == 10, "day 0: prompt, 10 days left");
    auto sameDay = updateSecurity::evaluateEnforcement(1000 * day + 100, 1000 * day, 10, 1000, true);
    check(!sameDay.promptToday && !sameDay.blocked, "same day: no second prompt");
    auto nextDay = updateSecurity::evaluateEnforcement(1001 * day, 1000 * day, 10, 1000, true);
    check(nextDay.promptToday && nextDay.daysLeft == 9, "next day: prompt again, 9 left");
    auto lastDay = updateSecurity::evaluateEnforcement(1009 * day + 5, 1000 * day, 10, 1008, true);
    check(!lastDay.blocked && lastDay.daysLeft == 1, "day 9: not blocked yet");
    auto expired = updateSecurity::evaluateEnforcement(1010 * day, 1000 * day, 10, 1010, true);
    check(expired.blocked && expired.promptToday && expired.daysLeft == 0, "day 10: blocked");
    auto optional = updateSecurity::evaluateEnforcement(1100 * day, 1000 * day, 10, 1100, false);
    check(!optional.blocked, "optional update never blocks");

    std::cout << (failures == 0 ? "ALL OK\n" : "FAILURES\n");
    return failures == 0 ? 0 : 1;
}

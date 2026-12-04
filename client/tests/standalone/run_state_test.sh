#!/usr/bin/env bash
# Builds the REAL smartConnectController.cpp against fake dependencies and runs the scenarios.
# Usage: client/tests/standalone/run_state_test.sh [path-to-qt-prefix]
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
client="$(cd "$here/../.." && pwd)"
qt="${1:-${QT_PREFIX:-/usr}}"
moc="${MOC:-$(command -v moc 2>/dev/null || true)}"
if [ -z "$moc" ]; then
    for candidate in "$qt/lib/qt6/moc" "$qt/libexec/moc"; do
        [ -x "$candidate" ] && moc="$candidate" && break
    done
fi
out="$(mktemp -d)"; trap 'rm -rf "$out"' EXIT
inc=(-I"$here/fakes" -I"$client" -I"$qt/include" -I"$qt/include/qt6" -I"$qt/include/qt6/QtCore")
"$moc" "${inc[@]}" "$client/core/controllers/smartConnectController.h" -o "$out/moc_smart.cpp"
"$moc" "${inc[@]}" "$here/fakes/core/controllers/connectionController.h" -o "$out/moc_conn.cpp"
"$moc" "${inc[@]}" "$client/core/utils/containerEnum.h" -o "$out/moc_enum.cpp"
g++ -std=c++17 -Wall -Wextra -Wno-unused-parameter -fPIC "${inc[@]}" \
    "$here/smartConnectStateTest.cpp" "$client/core/controllers/smartConnectController.cpp" \
    "$client/core/utils/connectionHealth.cpp" "$client/core/utils/protocolFallback.cpp" \
    "$out/moc_smart.cpp" "$out/moc_conn.cpp" "$out/moc_enum.cpp" \
    -L"$qt/lib" -Wl,-rpath,"$qt/lib" -lQt6Core -o "$out/state_test"
"$out/state_test" 2>&1 | grep -v "^QObject\|^qt.core"

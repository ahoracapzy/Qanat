#!/usr/bin/env bash
# Builds and runs the standalone tests. Needs g++ and Qt 6 (Core) development files.
# Usage:  client/tests/standalone/run.sh [path-to-qt-prefix]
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
out="$(mktemp -d)"
trap 'rm -rf "$out"' EXIT
"$moc" "$client/core/utils/containerEnum.h" -o "$out/moc_containerEnum.cpp"
g++ -std=c++17 -Wall -Wextra -fPIC \
    -I"$client" -I"$qt/include" -I"$qt/include/qt6" -I"$qt/include/qt6/QtCore" -I"$qt/include/QtCore" -I"$qt/include/qt6/QtCore" \
    "$here/smartConnectTest.cpp" \
    "$client/core/utils/connectionHealth.cpp" \
    "$client/core/utils/protocolFallback.cpp" \
    "$out/moc_containerEnum.cpp" \
    -L"$qt/lib" -Wl,-rpath,"$qt/lib" -lQt6Core -o "$out/smartConnectTest"
"$out/smartConnectTest"

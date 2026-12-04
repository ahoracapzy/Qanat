#!/usr/bin/env bash
# Runs both standalone test programs. Needs g++ and Qt 6 (Core) development files.
# Usage: client/tests/standalone/run_all.sh [path-to-qt-prefix]
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
"$here/run.sh" "$@"
"$here/run_state_test.sh" "$@"
echo "All standalone tests passed."

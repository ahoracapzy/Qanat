#!/usr/bin/env bash
# Uploads a signed release to your own server, in the safe order.
#
#   tools/update_server/deploy.sh dist user@your-server /var/www/updates/qanat [ssh-port]
#
# Optional environment variables:
#   PUBLIC_KEY   check the signature before uploading anything
#   BASE_URL     after the upload, download manifest.json from this URL and compare
#
# Works in Git Bash on Windows (needs ssh and scp, which Git for Windows includes).
set -euo pipefail

if [ "$#" -lt 3 ]; then
    echo "Usage: $0 <dist-folder> <user@host> <remote-folder> [ssh-port]" >&2
    exit 2
fi

dist="$1"
target="$2"
remote="${3%/}"
port="${4:-22}"
here="$(cd "$(dirname "$0")" && pwd)"

SSH="${SSH:-ssh}"
SCP="${SCP:-scp}"
PYTHON="${PYTHON:-}"
if [ -z "$PYTHON" ]; then
    if command -v python3 >/dev/null 2>&1; then PYTHON=python3; else PYTHON=python; fi
fi

fail() { echo "ERROR: $*" >&2; exit 1; }

[ -f "$dist/manifest.json" ]     || fail "$dist/manifest.json not found. Run release_tool.py publish first."
[ -f "$dist/manifest.json.sig" ] || fail "$dist/manifest.json.sig not found."
[ -d "$dist/files" ]             || fail "$dist/files not found."

case "$remote" in
    /*) ;;
    *) fail "The remote folder must be an absolute path, for example /var/www/updates/qanat" ;;
esac
case "$remote" in
    *[!A-Za-z0-9/_.-]*) fail "The remote folder may only contain letters, digits, / _ . -" ;;
esac
case "$target" in
    *[!A-Za-z0-9@._-]*) fail "The server must look like user@host" ;;
esac
case "$port" in
    ''|*[!0-9]*) fail "The ssh port must be a number" ;;
esac

if [ -n "${PUBLIC_KEY:-}" ]; then
    "$PYTHON" "$here/release_tool.py" verify --public-key "$PUBLIC_KEY" --manifest "$dist/manifest.json"
else
    echo "Note: PUBLIC_KEY is not set, so the signature is not checked before uploading."
fi

# Every installer that the manifest points to must be in dist/files, with the right hash.
"$PYTHON" - "$dist" <<'PY'
import hashlib, json, os, sys
dist = sys.argv[1]
manifest = json.load(open(os.path.join(dist, "manifest.json"), encoding="utf-8"))
downloads = manifest.get("downloads", {})
if not downloads:
    sys.exit("ERROR: the manifest lists no downloads")
for platform, item in downloads.items():
    name = item["url"].rsplit("/", 1)[-1]
    path = os.path.join(dist, "files", name)
    if not os.path.isfile(path):
        sys.exit(f"ERROR: {name} ({platform}) is in the manifest but missing from {dist}/files")
    digest = hashlib.sha256(open(path, "rb").read()).hexdigest()
    if digest != item["sha256"].lower():
        sys.exit(f"ERROR: {name} does not match the checksum in the manifest")
print("Manifest and installers match.")
PY

sshopts=(-p "$port")
scpopts=(-P "$port")

echo "Uploading installers..."
"$SSH" "${sshopts[@]}" "$target" "mkdir -p '$remote/files'"
"$SCP" "${scpopts[@]}" "$dist"/files/* "$target:$remote/files/"

echo "Uploading the manifest (last, so clients never see a link to a missing file)..."
"$SCP" "${scpopts[@]}" "$dist/manifest.json"     "$target:$remote/manifest.json.tmp"
"$SCP" "${scpopts[@]}" "$dist/manifest.json.sig" "$target:$remote/manifest.json.sig.tmp"
"$SSH" "${sshopts[@]}" "$target" "cd '$remote' && mv -f manifest.json.sig.tmp manifest.json.sig && mv -f manifest.json.tmp manifest.json"

if [ -n "${BASE_URL:-}" ]; then
    echo "Checking $BASE_URL ..."
    tmp="$(mktemp)"
    trap 'rm -f "$tmp"' EXIT
    curl -fsS "${BASE_URL%/}/manifest.json" -o "$tmp" || fail "Could not download the manifest from $BASE_URL"
    cmp -s "$tmp" "$dist/manifest.json" || fail "The server returns a different manifest than the one uploaded"
    echo "The server returns the new manifest."
fi

echo "Done."

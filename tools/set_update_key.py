#!/usr/bin/env python3
"""Puts the public half of your update signing key into the app's source.

    python tools/update_server/release_tool.py keygen     (once: creates update_private.key)
    python tools/set_update_key.py                        (copies its public key into client/CMakeLists.txt)

Do this BEFORE the first release is built. Apps check every update against the public key that
was built into them, so it must belong to the private key you will sign with.
update_private.key never goes to GitHub (.gitignore and tools/first_upload.sh both refuse it).
Back it up somewhere safe: if it is lost, installed apps can never accept another update.
"""
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
CMAKE = ROOT / "client" / "CMakeLists.txt"
LINE = re.compile(r'(set\(UPDATE_PUBLIC_KEY ")([A-Za-z0-9+/]{43}=)(")')


def main():
    if not (ROOT / "update_private.key").exists():
        print("update_private.key was not found in this folder.\n"
              "Create it first:  python tools/update_server/release_tool.py keygen")
        return 1
    result = subprocess.run([sys.executable, str(ROOT / "tools" / "update_server" / "release_tool.py"), "pubkey"],
                            cwd=ROOT, capture_output=True, text=True)
    new = result.stdout.strip()
    if result.returncode != 0 or not re.fullmatch(r"[A-Za-z0-9+/]{43}=", new):
        print("Could not read the public key from update_private.key:", result.stderr.strip() or result.stdout.strip())
        return 1
    text = CMAKE.read_text(encoding="utf-8")
    match = LINE.search(text)
    if not match:
        print("Could not find the UPDATE_PUBLIC_KEY line in client/CMakeLists.txt")
        return 1
    if match.group(2) == new:
        print("The app already contains the public key of this update_private.key. Nothing to do.")
        return 0
    CMAKE.write_text(LINE.sub(lambda m: m.group(1) + new + m.group(3), text, count=1), encoding="utf-8")
    print(f"Updated client/CMakeLists.txt\n  old: {match.group(2)}\n  new: {new}")
    print("Now run:  python tools/preflight.py   and then upload again:  bash tools/first_upload.sh <repo-url>")
    return 0


if __name__ == "__main__":
    sys.exit(main())

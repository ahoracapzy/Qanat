#!/usr/bin/env python3
"""Release tool for the in-app update channel.

  python release_tool.py keygen
  python release_tool.py publish --version 1.0.1.0 --files-url https://updates.example.com/qanat/files \
      --windows Qanat_1.0.1.0_windows_x64.exe --grace-days 10 --required --notes notes.json
  python release_tool.py verify --public-key <base64> --manifest dist/manifest.json
  python release_tool.py pubkey            (prints the public key of your private key)

Needs:  pip install cryptography
"""
import argparse
import base64
import datetime
import hashlib
import json
import os
import pathlib
import re
import sys

try:
    from cryptography.hazmat.primitives import serialization
    from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey, Ed25519PublicKey
    from cryptography.exceptions import InvalidSignature
except ImportError:
    sys.exit("Missing dependency. Run:  pip install cryptography")

KEY_FILE = pathlib.Path("update_private.key")
PLATFORMS = ("windows", "macos", "linux")


def b64(data: bytes) -> str:
    return base64.b64encode(data).decode("ascii")


def load_private_key(path: pathlib.Path) -> Ed25519PrivateKey:
    seed = base64.b64decode(path.read_text().strip())
    return Ed25519PrivateKey.from_private_bytes(seed)


def public_key_b64(key: Ed25519PrivateKey) -> str:
    raw = key.public_key().public_bytes(serialization.Encoding.Raw, serialization.PublicFormat.Raw)
    return b64(raw)


def sha256_of(path: pathlib.Path) -> str:
    digest = hashlib.sha256()
    with open(path, "rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def cmd_keygen(args):
    if KEY_FILE.exists() and not args.force:
        sys.exit(f"{KEY_FILE} already exists. Refusing to overwrite (use --force only if you really want a new key).")
    key = Ed25519PrivateKey.generate()
    seed = key.private_bytes(serialization.Encoding.Raw, serialization.PrivateFormat.Raw, serialization.NoEncryption())
    KEY_FILE.write_text(b64(seed) + "\n")
    try:
        os.chmod(KEY_FILE, 0o600)
    except OSError:
        pass
    print(f"Private key saved to {KEY_FILE}  (keep it secret, never upload it to GitHub)")
    print("Public key (put it in the GitHub secret UPDATE_PUBLIC_KEY):")
    print(public_key_b64(key))


def cmd_pubkey(args):
    key = load_private_key(pathlib.Path(args.key))
    print(public_key_b64(key))


def cmd_publish(args):
    if not args.files_url.startswith("https://"):
        sys.exit("--files-url must start with https://")
    if not re.fullmatch(r"\d+\.\d+\.\d+\.\d+", args.version):
        sys.exit("--version must have four numbers, for example 1.2.0.0")
    if not 0 <= int(args.grace_days) <= 365:
        sys.exit("--grace-days must be between 0 and 365")
    key = load_private_key(pathlib.Path(args.key))
    out = pathlib.Path(args.out)
    (out / "files").mkdir(parents=True, exist_ok=True)

    downloads = {}
    for platform in PLATFORMS:
        file_arg = getattr(args, platform)
        if not file_arg:
            continue
        source = pathlib.Path(file_arg)
        if not source.is_file():
            sys.exit(f"File not found: {source}")
        target = out / "files" / source.name
        if source.resolve() != target.resolve():
            target.write_bytes(source.read_bytes())
        downloads[platform] = {
            "url": f"{args.files_url.rstrip('/')}/{source.name}",
            "sha256": sha256_of(source),
            "size": source.stat().st_size,
        }
    if not downloads:
        sys.exit("Give at least one of --windows / --macos / --linux")

    notes = {}
    if args.notes:
        notes = json.loads(pathlib.Path(args.notes).read_text(encoding="utf-8"))

    manifest = {
        "version": args.version,
        "release_date": args.release_date or datetime.date.today().isoformat(),
        "issued_at": datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds"),
        "required": bool(args.required),
        "grace_days": int(args.grace_days),
        "description": notes.get("description", ""),
        "tags": notes.get("tags", []),
        "new_features": notes.get("new_features", []),
        "improvements": notes.get("improvements", []),
        "bug_fixes": notes.get("bug_fixes", []),
        "release_page": args.release_page or "",
        "downloads": downloads,
    }

    data = (json.dumps(manifest, indent=2, ensure_ascii=False) + "\n").encode("utf-8")
    (out / "manifest.json").write_bytes(data)
    (out / "manifest.json.sig").write_text(b64(key.sign(data)) + "\n")
    print(f"Wrote {out / 'manifest.json'} and {out / 'manifest.json.sig'}")
    print(f"Upload the whole '{out}' folder content to your server (manifest.json, manifest.json.sig, files/).")


def cmd_verify(args):
    manifest = pathlib.Path(args.manifest)
    signature = pathlib.Path(str(manifest) + ".sig")
    public = Ed25519PublicKey.from_public_bytes(base64.b64decode(args.public_key))
    try:
        public.verify(base64.b64decode(signature.read_text().strip()), manifest.read_bytes())
    except InvalidSignature:
        sys.exit("INVALID signature")
    print("Signature OK")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)

    keygen = sub.add_parser("keygen")
    keygen.add_argument("--force", action="store_true")
    keygen.set_defaults(func=cmd_keygen)

    publish = sub.add_parser("publish")
    publish.add_argument("--version", required=True)
    publish.add_argument("--files-url", required=True)
    publish.add_argument("--windows")
    publish.add_argument("--macos")
    publish.add_argument("--linux")
    publish.add_argument("--notes")
    publish.add_argument("--required", action="store_true", help="make the update mandatory after the grace period")
    publish.add_argument("--grace-days", type=int, default=10)
    publish.add_argument("--release-date")
    publish.add_argument("--release-page")
    publish.add_argument("--key", default=str(KEY_FILE))
    publish.add_argument("--out", default="dist")
    publish.set_defaults(func=cmd_publish)

    pubkey = sub.add_parser("pubkey", help="print the public key that belongs to your private key")
    pubkey.add_argument("--key", default=str(KEY_FILE))
    pubkey.set_defaults(func=cmd_pubkey)

    verify = sub.add_parser("verify")
    verify.add_argument("--public-key", required=True)
    verify.add_argument("--manifest", required=True)
    verify.set_defaults(func=cmd_verify)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()

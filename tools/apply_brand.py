#!/usr/bin/env python3
"""Apply brand/brand.json to the whole project.

Run from the project root:   python tools/apply_brand.py

It replaces the previously applied values (stored in brand/.applied.json) with the
current values from brand/brand.json, so it can be run again and again safely.
"""
import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
BRAND = ROOT / "brand" / "brand.json"
APPLIED = ROOT / "brand" / ".applied.json"

KEYS = ["name", "slug", "repo", "github_user", "telegram_handle",
        "contact_email", "website", "update_base_url"]

SKIP_DIRS = {".git", "3rd", "flagKit", "node_modules", "build"}
TEXT_EXT = {".qml", ".cpp", ".h", ".hpp", ".cmake", ".txt", ".md", ".json", ".ts",
            ".yml", ".yaml", ".html", ".xml", ".py", ".sh", ".bat", ".in", ".ps1",
            ".svg", ".qrc", ".pro", ".iss", ".wxs", ".js", ".css", ".license", ".cff", ".desktop", ".service", ".plist", ".cmd"}


def load(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def main():
    new = load(BRAND)
    old = load(APPLIED) if APPLIED.exists() else None
    if old is None:
        print("No previous state found: nothing to replace. Missing brand/.applied.json.")
        return 1

    # Longest values first, so a long URL is replaced before the short name inside it.
    pairs = [(old[k], new[k]) for k in KEYS if old.get(k) and new.get(k) and old[k] != new[k]]
    pairs.sort(key=lambda p: len(p[0]), reverse=True)
    if not pairs:
        print("Brand values did not change. Nothing to do.")
        return 0

    changed = 0
    for path in ROOT.rglob("*"):
        if not path.is_file():
            continue
        if any(part in SKIP_DIRS for part in path.relative_to(ROOT).parts):
            continue
        if path == APPLIED or path.suffix.lower() not in TEXT_EXT:
            continue
        try:
            text = path.read_text(encoding="utf-8")
        except (UnicodeDecodeError, OSError):
            continue
        out = text
        for a, b in pairs:
            out = out.replace(a, b)
        if out != text:
            path.write_text(out, encoding="utf-8", newline="")
            changed += 1

    if old["name"] != new["name"]:
        data_dir = ROOT / "deploy" / "data"
        for path in sorted(data_dir.rglob("*")):
            if path.is_file() and old["name"] in path.name:
                path.rename(path.with_name(path.name.replace(old["name"], new["name"])))

    with open(APPLIED, "w", encoding="utf-8") as f:
        json.dump({k: new[k] for k in KEYS}, f, indent=2)
    print(f"Done. {changed} files updated.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

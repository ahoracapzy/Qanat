#!/usr/bin/env python3
"""Changes the GitHub account name that appears in links all over the project.

    python tools/set_github_user.py NEW_NAME            change it
    python tools/set_github_user.py NEW_NAME --check    only show what would change

It changes only GitHub addresses:
    github.com/OLD/...        raw.githubusercontent.com/OLD/...     api.github.com/repos/OLD/...
    img.shields.io/github/.../OLD/...                                OLD.github.io

It does NOT touch Telegram, e-mail, the website or the publisher name. Those also contain the
same word and are the reason a plain search-and-replace would break the project.
Run it before your first commit, then run  python tools/preflight.py.
"""
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
BRAND = ROOT / "brand" / "brand.json"
APPLIED = ROOT / "brand" / ".applied.json"
SKIP_DIRS = {".git", "node_modules", "build", "3rd"}
TEXT_EXT = {".cpp", ".h", ".qml", ".cmake", ".txt", ".json", ".yml", ".yaml", ".md", ".py", ".sh", ".bat", ".ts",
            ".qrc", ".in", ".xml", ".html", ".cff", ".js", ".css", ".toml", ".plist", ".desktop", ".service"}


def patterns(old):
    o = re.escape(old)
    return [
        # a repository or profile address: github.com/OLD, raw..., api... and shields.io paths
        re.compile(rf"(?<=github\.com/){o}(?![\w-])", re.I),
        re.compile(rf"(?<=githubusercontent\.com/){o}(?![\w-])", re.I),
        re.compile(rf"(?<=api\.github\.com/repos/){o}(?![\w-])", re.I),
        re.compile(rf"(?<=img\.shields\.io/github/)([\w./-]*?/){o}(?=/)", re.I),
        # the GitHub Pages address: OLD.github.io
        re.compile(rf"(?<![\w-]){o}(?=\.github\.io)", re.I),
    ]


def sub(text, old, new):
    count = 0
    for i, rx in enumerate(patterns(old)):
        if i == 3:  # shields.io keeps the part before the account name
            text, n = rx.subn(lambda m: m.group(1) + new, text)
        else:
            text, n = rx.subn(new, text)
        count += n
    return text, count


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    check = "--check" in sys.argv
    if len(args) != 1:
        print(__doc__)
        return 2
    new = args[0]
    if not re.fullmatch(r"[A-Za-z0-9](?:[A-Za-z0-9-]{0,37}[A-Za-z0-9])?", new) or "--" in new:
        print("A GitHub name has only letters, digits and single hyphens, and cannot start or end with a hyphen.")
        return 2
    brand = json.loads(BRAND.read_text(encoding="utf-8"))
    old = brand["github_user"]
    if old.lower() == new.lower():
        print(f"The GitHub name is already {old}. Nothing to do.")
        return 0

    total = 0
    changed = []
    for path in sorted(ROOT.rglob("*")):
        if not path.is_file() or any(part in SKIP_DIRS for part in path.relative_to(ROOT).parts):
            continue
        if path.suffix.lower() not in TEXT_EXT:
            continue
        try:
            text = path.read_text(encoding="utf-8")
        except UnicodeDecodeError:
            continue
        updated, n = sub(text, old, new)
        if n:
            total += n
            changed.append((path.relative_to(ROOT), n))
            if not check:
                path.write_text(updated, encoding="utf-8")

    if not check:
        for file in (BRAND, APPLIED):
            if file.exists():
                data = json.loads(file.read_text(encoding="utf-8"))
                data["github_user"] = new
                file.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")

    for rel, n in changed:
        print(f"  {n:3d}  {rel}")
    print(f"{'Would change' if check else 'Changed'} {total} address(es) in {len(changed)} file(s): {old} -> {new}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

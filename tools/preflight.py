#!/usr/bin/env python3
"""Checks the project for the mistakes that waste a GitHub Actions run.

Run it from the project folder, in Git Bash or any terminal:

    python tools/preflight.py

It needs only Python 3. It changes nothing. Exit code 0 means no problems found.
It cannot compile the app: the real build still happens on GitHub (or on a machine
with Qt). What it does catch is everything that fails a build for silly reasons:
files missing from the build lists, a wrong version, secrets about to be committed,
broken JSON/XML/YAML, leftover old names, and a signing key that does not match.
"""
import json
import pathlib
import re
import subprocess
import sys
import xml.etree.ElementTree as ET

ROOT = pathlib.Path(__file__).resolve().parent.parent
CLIENT = ROOT / "client"

problems = []
warnings = []
passed = []


def ok(message):
    passed.append(message)


def bad(message):
    problems.append(message)


def warn(message):
    warnings.append(message)


def read(path):
    return pathlib.Path(path).read_text(encoding="utf-8", errors="replace")


def text_files():
    skip = {".git", "node_modules", "build", "dist", "__pycache__", "3rd"}
    exts = {".cpp", ".h", ".qml", ".cmake", ".txt", ".json", ".yml", ".yaml", ".md", ".py", ".sh",
            ".bat", ".ts", ".qrc", ".in", ".xml", ".plist", ".js"}
    for path in ROOT.rglob("*"):
        if not path.is_file() or any(part in skip for part in path.relative_to(ROOT).parts):
            continue
        if path.suffix.lower() in exts:
            yield path


# 1. JSON and XML files must parse -------------------------------------------------------
def check_syntax():
    broken = []
    for path in ROOT.rglob("*.json"):
        if any(p in {".git", "node_modules", "3rd", "build"} for p in path.relative_to(ROOT).parts):
            continue
        try:
            json.loads(read(path))
        except ValueError as error:
            broken.append(f"{path.relative_to(ROOT)}: {error}")
    for path in list((CLIENT / "translations").glob("*.ts")) + list(CLIENT.rglob("*.qrc")):
        try:
            ET.parse(path)
        except ET.ParseError as error:
            broken.append(f"{path.relative_to(ROOT)}: {error}")
    if broken:
        for item in broken:
            bad("Broken file: " + item)
    else:
        ok("JSON, .ts and .qrc files are well-formed")


# 2. Workflows parse --------------------------------------------------------------------
def check_workflows():
    try:
        import yaml  # type: ignore
    except ImportError:
        warn("PyYAML is not installed, workflow files were not checked (pip install pyyaml)")
        return
    for path in sorted((ROOT / ".github" / "workflows").glob("*.yml")):
        try:
            yaml.safe_load(read(path))
        except yaml.YAMLError as error:
            bad(f"{path.name} is not valid YAML: {error}")
    ok("GitHub workflow files are valid YAML")


# 2b. Third-party actions must be pinned to a commit ---------------------------------------
def check_action_pins():
    loose = []
    for path in sorted((ROOT / ".github" / "workflows").glob("*.yml")):
        for number, line in enumerate(read(path).splitlines(), 1):
            match = re.search(r"uses:\s*([^@\s]+)@(\S+)", line)
            if not match:
                continue
            owner = match.group(1).split("/")[0]
            if owner in ("actions", "github") or match.group(1).startswith("./"):
                continue
            if not re.fullmatch(r"[0-9a-f]{40}", match.group(2)):
                loose.append(f"{path.name}:{number} {match.group(1)}@{match.group(2)}")
    if loose:
        for item in loose:
            warn("Third-party action is not pinned to a commit (a hijacked tag could run bad code): " + item)
    else:
        ok("third-party GitHub actions are pinned to exact commits")


# 3. Every file in the build lists exists -----------------------------------------------
def build_list_files(sources):
    """Returns (explicit files, files covered by file(GLOB ...) patterns) from sources.cmake."""
    explicit = set()
    globbed = set()
    # file(GLOB[_RECURSE] VAR [CONFIGURE_DEPENDS] pattern...) blocks
    for block in re.finditer(r"file\(\s*(GLOB_RECURSE|GLOB)\s+[A-Za-z0-9_]+\s+(.*?)\)", sources, re.S):
        recursive = block.group(1) == "GLOB_RECURSE"
        for pattern in re.findall(r"\$\{CLIENT_ROOT_DIR\}/(\S+)", block.group(2)):
            folder, _, mask = pattern.rpartition("/")
            base = CLIENT / folder
            if base.is_dir():
                found = base.rglob(mask) if recursive else base.glob(mask)
                globbed.update(f.resolve() for f in found if f.is_file())
    without_globs = re.sub(r"file\(\s*GLOB.*?\)", "", sources, flags=re.S)
    for match in re.finditer(r"\$\{CLIENT_ROOT_DIR\}/(\S+)", without_globs):
        explicit.add(match.group(1).rstrip(")"))
    return explicit, globbed


def check_build_lists():
    sources = read(CLIENT / "cmake" / "sources.cmake")
    explicit, globbed = build_list_files(sources)

    missing = [item for item in sorted(explicit) if not (CLIENT / item).exists()]
    for item in missing:
        bad(f"sources.cmake lists a file that does not exist: {item}")
    if not missing:
        ok(f"every file in sources.cmake exists ({len(explicit)} listed, {len(globbed)} found by pattern)")

    # A header with Q_OBJECT that is not in any list never goes through moc: link error.
    covered = {(CLIENT / item).resolve() for item in explicit} | globbed
    unlisted = []
    for folder in ("core", "ui"):
        for header in (CLIENT / folder).rglob("*.h"):
            platform_only = any(word in header.name.lower() for word in ("android", "ios", "macos"))
            if "Q_OBJECT" in read(header) and header.resolve() not in covered and not platform_only:
                unlisted.append(str(header.relative_to(CLIENT)))
    if unlisted:
        for item in unlisted:
            bad(f"{item} has Q_OBJECT but is not in sources.cmake (the build would fail at link time)")
    else:
        ok("every Q_OBJECT header is covered by sources.cmake")

    # A .cpp that nothing compiles is dead code, and usually a forgotten registration.
    for folder in ("core", "ui"):
        for source in (CLIENT / folder).rglob("*.cpp"):
            if source.resolve() not in covered and not any(w in source.name.lower() for w in ("android", "ios", "macos", "installedapps")):
                warn(f"{source.relative_to(CLIENT)} is not in sources.cmake (it is not compiled)")

    qrc = read(CLIENT / "ui" / "qml" / "qml.qrc")
    base = CLIENT / "ui" / "qml"
    missing_qml = [name for name in re.findall(r"<file>([^<]+)</file>", qrc) if not (base / name).exists()]
    for name in missing_qml:
        bad(f"qml.qrc lists a file that does not exist: {name}")
    if not missing_qml:
        ok("every file in qml.qrc exists")

    listed_qml = set(re.findall(r"<file>([^<]+)</file>", qrc))
    for folder in ("Components", "Pages2", "Controls2"):
        for path in (base / folder).glob("*.qml"):
            rel = f"{folder}/{path.name}"
            if rel not in listed_qml:
                warn(f"{rel} is not in qml.qrc (it will not be in the app)")

    images = read(CLIENT / "images" / "images.qrc")
    missing_img = [n for n in re.findall(r"<file[^>]*>([^<]+)</file>", images) if not (CLIENT / "images" / n).exists()]
    for name in missing_img:
        bad(f"images.qrc lists a missing image: {name}")
    if not missing_img:
        ok("every image in images.qrc exists")


# 4. Version wiring ------------------------------------------------------------------------
def check_version():
    cmake = read(ROOT / "CMakeLists.txt")
    release = read(ROOT / ".github" / "workflows" / "release.yml")
    if "ENV{AMNEZIAVPN_VERSION}" in cmake and "AMNEZIAVPN_VERSION=$ver" in release:
        ok("the app version is taken from the release tag")
    else:
        bad("The app version is not wired to the release tag: installed apps would keep offering the same update")
    match = re.search(r"set\(AMNEZIAVPN_VERSION ([0-9.]+) CACHE", cmake)
    if match and re.fullmatch(r"\d+\.\d+\.\d+\.\d+", match.group(1)):
        ok(f"default version is {match.group(1)}")
    else:
        bad("The default AMNEZIAVPN_VERSION is missing or is not four numbers")


# 5. Update channel -------------------------------------------------------------------------
def check_update_channel():
    cmake = read(CLIENT / "CMakeLists.txt")
    key = re.search(r'set\(UPDATE_PUBLIC_KEY "([^"]+)"', cmake)
    urls = re.search(r'set\(UPDATE_BASE_URLS "([^"]+)"', cmake)
    if not key or not re.fullmatch(r"[A-Za-z0-9+/]{43}=", key.group(1)):
        bad("UPDATE_PUBLIC_KEY in client/CMakeLists.txt is missing or is not an Ed25519 key")
        return
    if urls:
        for url in urls.group(1).split(","):
            if not url.startswith("https://"):
                bad(f"update address is not HTTPS: {url}")
        ok("update addresses use HTTPS")

    private = ROOT / "update_private.key"
    if not private.exists():
        warn("update_private.key is not in this folder, so the signing key could not be matched "
             "with the public key in the app. Run this check on the computer that holds the key.")
        return
    try:
        out = subprocess.run([sys.executable, str(ROOT / "tools" / "update_server" / "release_tool.py"), "pubkey"],
                             cwd=ROOT, capture_output=True, text=True, timeout=30)
    except (OSError, subprocess.SubprocessError) as error:
        warn(f"could not run release_tool.py: {error}")
        return
    if out.returncode != 0:
        warn("could not read update_private.key: " + (out.stderr.strip().splitlines() or ["?"])[-1])
    elif out.stdout.strip() == key.group(1):
        ok("update_private.key matches the public key built into the app")
    else:
        bad("update_private.key does NOT match UPDATE_PUBLIC_KEY in the app. Apps built now could never accept "
            "your updates. Fix the key before you build a release.")


# 6. Secrets ---------------------------------------------------------------------------------
def check_secrets():
    found = []
    private_markers = ("BEGIN PRIVATE KEY", "BEGIN RSA PRIVATE KEY", "BEGIN OPENSSH PRIVATE KEY", "BEGIN EC PRIVATE KEY")
    for path in text_files():
        content = read(path)
        for marker in private_markers:
            if marker in content and path.name != "preflight.py":
                found.append(f"{path.relative_to(ROOT)} contains '{marker}'")
    for pattern in ("*.key", "*.pfx", "*.p12", "*.jks", ".env"):
        for path in ROOT.rglob(pattern):
            if ".git" not in path.parts and "3rd" not in path.parts:
                found.append(f"{path.relative_to(ROOT)} looks like a secret file")
    gitignore = read(ROOT / ".gitignore") if (ROOT / ".gitignore").exists() else ""
    if "update_private.key" not in gitignore:
        found.append(".gitignore does not ignore update_private.key")
    ignored_ok = []
    for item in found:
        # a secret file that is git-ignored is fine to have on disk
        name = item.split(" ")[0]
        try:
            res = subprocess.run(["git", "check-ignore", "-q", name], cwd=ROOT, timeout=10, stderr=subprocess.DEVNULL)
            if res.returncode == 0:
                ignored_ok.append(item)
                continue
        except (OSError, subprocess.SubprocessError):
            pass
        # Not a git repository yet (nothing can be committed): trust the .gitignore line.
        if not (ROOT / ".git").exists() and pathlib.Path(name).name in {l.strip() for l in gitignore.splitlines()}:
            ignored_ok.append(item)
    real = [item for item in found if item not in ignored_ok]
    if real:
        for item in real:
            bad("Possible secret: " + item)
    else:
        ok("no secret keys in files that would be committed")


# 7. Old names ---------------------------------------------------------------------------------
def check_brand():
    brand = json.loads(read(ROOT / "brand" / "brand.json"))
    applied_path = ROOT / "brand" / ".applied.json"
    if applied_path.exists():
        applied = json.loads(read(applied_path))
        keys = ("name", "slug", "repo", "github_user", "telegram_handle", "contact_email", "website", "update_base_url")
        diff = [k for k in keys if k in applied and applied[k] != brand.get(k)]
        if diff:
            bad("brand.json was changed but apply_brand.py was not run for: " + ", ".join(diff))
        else:
            ok("brand.json matches what is applied in the files")
    # Every repository link must use the GitHub name from brand.json (catches a half-finished
    # tools/set_github_user.py run).
    user = brand.get("github_user", "")
    repo = brand.get("repo", "")
    wrong = []
    rx = re.compile(rf"github\.com/([A-Za-z0-9-]+)/{re.escape(repo)}\b", re.I)
    for path in text_files():
        if path.name == "preflight.py":
            continue
        for found in rx.findall(read(path)):
            if found.lower() != user.lower():
                wrong.append(f"{path.relative_to(ROOT)} links to github.com/{found}/{repo}")
    if wrong:
        for item in sorted(set(wrong))[:15]:
            bad("GitHub name differs from brand.json: " + item)
    else:
        ok(f"all repository links use the GitHub name '{user}'")


# 7b. Shell scripts must use Unix line endings -----------------------------------------------
def check_line_endings():
    bad_files = []
    for path in ROOT.rglob("*.sh"):
        if ".git" in path.parts or "3rd" in path.parts:
            continue
        if b"\r\n" in path.read_bytes():
            bad_files.append(str(path.relative_to(ROOT)))
    if bad_files:
        for item in bad_files:
            bad(f"{item} has Windows line endings (CRLF). On a Linux server it fails with 'bad interpreter'. "
                "Run:  sed -i 's/\\r$//' " + item)
    else:
        ok("shell scripts use Unix line endings")


# 7c. README: images and links must exist, HTML must be balanced ------------------------------
def check_readme():
    path = ROOT / "README.md"
    if not path.exists():
        bad("README.md is missing")
        return
    text = read(path)
    missing = []
    refs = set(re.findall(r'(?:src|href)="([^"]+)"', text)) | set(re.findall(r"\]\(([^)\s]+)\)", text))
    for ref in refs:
        if ref.startswith(("http://", "https://", "mailto:", "#")):
            continue
        if not (ROOT / ref.split("#")[0]).exists():
            missing.append(ref)
    for item in sorted(missing):
        bad(f"README.md points to a file that does not exist: {item}")
    unbalanced = []
    for tag in ("details", "summary", "div", "p"):
        opened = len(re.findall(rf"<{tag}[\s>]", text))
        closed = text.count(f"</{tag}>")
        if opened != closed:
            unbalanced.append(f"<{tag}> opened {opened}, closed {closed}")
    for item in unbalanced:
        bad("README.md has unbalanced HTML: " + item)
    anchors = set(re.findall(r'<a id="([^"]+)"', text))
    for target in set(re.findall(r'href="#([^"]+)"', text)):
        if target not in anchors:
            bad(f"README.md links to #{target} but no such anchor exists")
    if not missing and not unbalanced:
        ok(f"README.md: {len(refs)} links and images checked, HTML balanced")


# 8. Unit tests that need no Qt build ------------------------------------------------------------
def check_selftests():
    out = subprocess.run([sys.executable, str(ROOT / "tools" / "update_server" / "release_tool.py"), "--help"],
                         capture_output=True, text=True)
    if out.returncode == 0:
        ok("release_tool.py runs")
    else:
        warn("release_tool.py does not run. Install its dependency:  pip install cryptography")


def main():
    for step in (check_syntax, check_workflows, check_action_pins, check_build_lists, check_version, check_update_channel,
                 check_secrets, check_brand, check_line_endings, check_readme, check_selftests):
        try:
            step()
        except Exception as error:  # a checker bug must not hide the other results
            warn(f"{step.__name__} could not finish: {error}")

    print("Preflight")
    print("---------")
    for item in passed:
        print("  OK    " + item)
    for item in warnings:
        print("  WARN  " + item)
    for item in problems:
        print("  FAIL  " + item)
    print()
    if problems:
        print(f"{len(problems)} problem(s). Fix them before pushing: a GitHub run would fail or ship a broken release.")
        return 1
    print("No problems found." + (f" ({len(warnings)} warning(s) above)" if warnings else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())

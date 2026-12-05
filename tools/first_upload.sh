#!/usr/bin/env bash
# First upload of this project to a new, empty GitHub repository, in one go.
#
#   bash tools/first_upload.sh https://github.com/YOUR_NAME/qanat.git ["commit message"]
#
# It checks the project, makes one commit and pushes it. Safe to run again later: it uploads only
# what changed. Without a message, the commit says "Update [skip ci]". The words [skip ci] stop
# GitHub from starting a workflow. Git will ask you to sign in to GitHub the first time.
set -euo pipefail

REMOTE="${1:-}"
MESSAGE="${2:-Qanat 1.1.0.0: self-hosted VPN client with smart connection, live traffic and own-server updates [skip ci]}"
case "$MESSAGE" in *"[skip ci]"*) ;; *) MESSAGE="$MESSAGE [skip ci]" ;; esac
if [ -z "$REMOTE" ]; then
    echo "Usage: bash tools/first_upload.sh https://github.com/YOUR_NAME/qanat.git [\"commit message\"]" >&2
    exit 2
fi

cd "$(dirname "$0")/.."

say()  { printf '\n== %s\n' "$*"; }
fail() { printf '\nERROR: %s\n' "$*" >&2; exit 1; }

command -v git >/dev/null 2>&1 || fail "git is not installed."

PY=""
for candidate in python3 python py; do
    if command -v "$candidate" >/dev/null 2>&1 && "$candidate" --version >/dev/null 2>&1; then
        PY="$candidate"
        break
    fi
done
[ -n "$PY" ] || fail "Python 3 was not found. Install it from python.org, then try again."

say "1/5 Checking the project (preflight)"
if ! "$PY" tools/preflight.py; then
    fail "Preflight found problems (see FAIL above). Nothing was uploaded. Fix them or send me the output."
fi

say "2/5 Preparing the repository"
if [ ! -d .git ]; then
    git init -q -b main
fi
git checkout -q -B main
# Git for Windows prints thousands of harmless line-ending warnings otherwise. Local setting only.
git config core.autocrlf false
git config core.safecrlf false

if [ -z "$(git config user.name || true)" ]; then
    git config user.name "${GIT_NAME:-$(basename "$(dirname "$REMOTE")")}"
fi
if [ -z "$(git config user.email || true)" ]; then
    owner="$(basename "$(dirname "$REMOTE")")"
    git config user.email "${GIT_EMAIL:-${owner}@users.noreply.github.com}"
fi

say "3/5 Connecting to GitHub"
if git remote get-url origin >/dev/null 2>&1; then
    git remote set-url origin "$REMOTE"
else
    git remote add origin "$REMOTE"
fi
# If the repository already has files (an earlier upload), line this folder up with it first, so
# only the differences are sent, whichever folder this copy of the project was unpacked into.
if git ls-remote --exit-code --heads origin main >/dev/null 2>&1; then
    git fetch -q origin main
    if ! git rev-parse -q --verify HEAD >/dev/null 2>&1 || ! git merge-base --is-ancestor origin/main HEAD; then
        git reset -q --mixed origin/main
        echo "Lined up with the files already on GitHub."
    fi
fi

say "4/5 Making one commit"
git add -A
# Safety net: the signing key must never be uploaded.
if git diff --cached --name-only | grep -Eq '(^|/)update_private\.key$|\.pem$|\.pfx$|\.p12$'; then
    git reset -q
    fail "A private key file is about to be committed. Nothing was uploaded."
fi
if git diff --cached --quiet && git rev-parse -q --verify HEAD >/dev/null; then
    echo "Nothing new to commit."
else
    git commit -q -m "$MESSAGE"
    echo "Changed files in this commit: $(git show --name-only --format= HEAD | wc -l | tr -d ' ')"
fi

say "5/5 Uploading (a sign-in window may open)"
git push -u origin main

printf '\nDone. %s files are on GitHub.\n' "$(git ls-files | wc -l | tr -d ' ')"
echo "Next: open the repository on GitHub and check that README.md shows the pictures."

#!/usr/bin/env bash
# One-step project setup.
#   Windows:     double-click setup.cmd (it runs this script for you)
#   macOS/Linux: bash setup.sh
# Safe to run again, for example after switching computers.

fail() {
    echo
    echo "ERROR: $1"
    # "exit" would run the login shell's logout script, which clears the screen
    # and hides the error. "exec false" ends with a failure without doing that.
    exec false
}

cd "$(dirname "$0")/speaker" || fail "Cannot find the speaker folder next to this script."

case "$PWD" in
    *" "*) fail "The project path contains spaces: $PWD" ;;
esac

command -v make >/dev/null 2>&1 || fail "'make' was not found."

echo
echo "[1/4] Removing old build output..."
rm -rf build || fail "Could not delete the build folder. Close programs using it and try again."

echo
echo "[2/4] Downloading libraries (needs internet, can take several minutes)..."
make getlibs || fail "'make getlibs' failed."

echo
echo "[3/4] Creating VS Code settings for this computer..."
make vscode || fail "'make vscode' failed."

echo
echo "[4/4] Building..."
make build || fail "'make build' failed."

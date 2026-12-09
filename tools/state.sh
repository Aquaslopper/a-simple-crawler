#!/usr/bin/env bash
set -euo pipefail
# Dump text game state (player pos, dungeon map) via the exe's --state flag.
# This is the one runtime probe that needs no window, so it works wherever the
# binary exists.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh

EXE="${1:-./build/a-simple-crawler}"

if [ -x "$EXE" ]; then
  timeout 5s "$EXE" --state 2>&1
elif [ -f build/state.txt ]; then
  cat build/state.txt
else
  echo "no build yet — run tools/build.sh first" >&2
  echo "expected: player pos, dungeon map, active hotspot" >&2
  ls -1
  exit 1
fi

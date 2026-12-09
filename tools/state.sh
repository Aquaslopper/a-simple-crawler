#!/usr/bin/env bash
set -euo pipefail
# Dump text game state: player pos, dungeon map, active hotspot.
EXE="${1:-./build/a-simple-crawler}"
if [ -x "$EXE" ]; then
  timeout 5s "$EXE" --state 2>&1
elif [ -f build/state.txt ]; then
  cat build/state.txt
else
  echo "no build yet — run tools/build.sh first"
  echo "expected: player pos, dungeon map, active hotspot"
  ls -la
fi

#!/usr/bin/env bash
set -euo pipefail
# Run game headless for 1 frame and save out.png for agent viewing.
EXE="${1:-./build/a-simple-crawler}"
OUT="out.png"
if [ ! -x "$EXE" ]; then
  echo "error: exe not found at $EXE — run tools/build.sh first" >&2
  exit 1
fi
rm -f "$OUT" ./build/out.png
if command -v xvfb-run >/dev/null 2>&1; then
  xvfb-run -a timeout 10s "$EXE" --screenshot "$OUT" 2>&1 | tee screenshot.log || true
else
  timeout 10s "$EXE" --screenshot "$OUT" 2>&1 | tee screenshot.log || true
fi
# Fallback: game may have saved next to the exe.
if [ ! -f "$OUT" ] && [ -f ./build/out.png ]; then
  mv ./build/out.png "$OUT"
fi
if [ ! -f "$OUT" ]; then
  echo "error: $OUT not created — does the game support --screenshot?" >&2
  exit 1
fi
echo "saved $OUT"

#!/usr/bin/env bash
set -euo pipefail
# Capture a frame via the exe's --screenshot flag.
# Needs a display or xvfb; reports which one is missing instead of faking a PNG.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh

EXE="${1:-./build/a-simple-crawler}"
OUT="out.png"

if [ ! -x "$EXE" ]; then
  echo "error: exe not found at $EXE — run tools/build.sh first" >&2
  exit 1
fi
if ! has_display; then
  echo "error: no DISPLAY and no xvfb-run — cannot render a frame in this sandbox" >&2
  echo "       the game's --screenshot flag is the intended path on a host with a GPU/display" >&2
  exit 1
fi

rm -f "$OUT" ./build/out.png
runner="timeout 10s"
if [ -z "${DISPLAY:-}" ] && have xvfb-run; then
  runner="xvfb-run -a timeout 10s"
fi

$runner "$EXE" --screenshot "$OUT" 2>&1 | tee screenshot.log || true

# raylib writes next to the working directory it sees; accept that fallback.
if [ ! -f "$OUT" ] && [ -f ./build/out.png ]; then
  mv ./build/out.png "$OUT"
fi
if [ ! -f "$OUT" ]; then
  echo "error: $OUT not created — does the game support --screenshot?" >&2
  exit 1
fi
echo "saved $OUT"

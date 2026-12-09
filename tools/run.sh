#!/usr/bin/env bash
set -euo pipefail
# Run the native binary briefly and capture its log.
# Requires a display; this sandbox has none, so the script explains instead of hanging.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh

EXE="${1:-./build/a-simple-crawler}"

if [ ! -f "$EXE" ]; then
  echo "error: exe not found at $EXE — run tools/build.sh first" >&2
  exit 1
fi
if [ ! -x "$EXE" ]; then
  echo "error: $EXE exists but is not executable" >&2
  exit 1
fi
if ! has_display; then
  echo "error: no DISPLAY and no xvfb-run — a raylib window cannot open here" >&2
  echo "       run this on the host machine, or use the web build in tools/serve.sh" >&2
  exit 1
fi

echo "running $EXE (timeout 10s), log -> run.log"
if [ -n "${DISPLAY:-}" ]; then
  timeout 10s "$EXE" 2>&1 | tee run.log
else
  xvfb-run -a timeout 10s "$EXE" 2>&1 | tee run.log
fi

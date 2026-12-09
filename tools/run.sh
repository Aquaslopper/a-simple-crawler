#!/usr/bin/env bash
set -euo pipefail
# Run native EXE with timeout, capture logs to run.log.
EXE="${1:-./build/a-simple-crawler}"
if [ ! -x "$EXE" ]; then
  echo "error: exe not found at $EXE — run tools/build.sh first" >&2
  exit 1
fi
echo "running $EXE (timeout 10s)..."
timeout 10s "$EXE" 2>&1 | tee run.log

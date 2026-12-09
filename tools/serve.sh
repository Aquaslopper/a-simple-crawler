#!/usr/bin/env bash
set -euo pipefail
# Serve WASM build preview via python http.server.
DIR="${1:-build_web}"
PORT="${2:-8000}"
if [ ! -d "$DIR" ]; then
  DIR="web"
fi
if [ ! -d "$DIR" ]; then
  echo "error: no web build dir (tried build_web, web) — run tools/build_web.sh first" >&2
  exit 1
fi
echo "serving $DIR on http://0.0.0.0:$PORT"
cd "$DIR"
python3 -m http.server "$PORT" --bind 0.0.0.0

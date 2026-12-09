#!/usr/bin/env bash
set -euo pipefail
# Serve the web build for the arena live-preview proxy.
# Binds 0.0.0.0 so the platform can reach it; relative URLs only, no localhost calls.
cd "$(dirname "$0")/.." || exit 1

DIR="${1:-build_web}"
PORT="${2:-8000}"
if [ ! -d "$DIR" ]; then
  DIR="web"
fi
if [ ! -d "$DIR" ]; then
  echo "error: no web build dir (tried build_web, web) — run tools/build_web.sh first" >&2
  exit 1
fi

echo "serving $DIR on http://0.0.0.0:$PORT (preview is proxied by the platform)"
cd "$DIR"
python3 -m http.server "$PORT" --bind 0.0.0.0

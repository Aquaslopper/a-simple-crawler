#!/usr/bin/env bash
set -euo pipefail
# Configure + build the native binary via CMake.
# On the arena sandbox this is expected to fail at configure time because raylib
# needs X11/OpenGL; that is reported plainly instead of hanging on apt.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh

if [ ! -f CMakeLists.txt ]; then
  echo "error: no CMakeLists.txt in repo root yet" >&2
  exit 1
fi

if ! have cmake; then
  echo "error: cmake missing — run tools/fetch_deps.sh first" >&2
  exit 1
fi

if ! have pkg-config; then
  echo "note: pkg-config absent; CMake will fall back to downloading raylib from github"
fi

missing=$(missing_native_graphics)
if [ -n "$missing" ]; then
  echo "warning: cannot link a native binary in this environment:" >&2
  while read -r item; do
    [ -n "$item" ] && echo "  missing: $item" >&2
  done <<< "$missing"
  echo "note: CMake will fetch raylib from github (reachable) and then stop at" >&2
  echo "      'Could NOT find X11'. Run this script on a machine with X11/GL dev" >&2
  echo "      packages for a real build." >&2
fi

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release ${RAYLIB_DIR:+-DFETCHCONTENT_SOURCE_DIR_RAYLIB="$RAYLIB_DIR"}
cmake --build build --config Release

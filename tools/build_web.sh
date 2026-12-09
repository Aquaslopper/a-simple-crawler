#!/usr/bin/env bash
set -euo pipefail
# Build Web (WASM) via Emscripten + CMake.
if ! command -v emcc >/dev/null 2>&1; then
  echo "error: emcc not found — run tools/fetch_deps.sh first" >&2
  exit 1
fi
if [ ! -f CMakeLists.txt ]; then
  echo "error: no CMakeLists.txt in repo root yet" >&2
  exit 1
fi
mkdir -p build_web
emcmake cmake -S . -B build_web -DCMAKE_BUILD_TYPE=Release
cmake --build build_web --config Release

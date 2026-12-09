#!/usr/bin/env bash
set -euo pipefail
# Build Web (WASM) via Emscripten + CMake.
# Emscripten cannot be installed in the arena sandbox (storage.googleapis.com is
# blocked), so this fails fast with instructions rather than silently doing nothing.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh

if ! have emcc; then
  echo "error: emcc not found and cannot be installed here:" >&2
  echo "       the emsdk installer downloads from storage.googleapis.com, which this" >&2
  echo "       sandbox blocks. Run this on a host with emsdk activated:" >&2
  echo "         git clone https://github.com/emscripten-core/emsdk && ./emsdk install latest" >&2
  exit 1
fi
if [ ! -f CMakeLists.txt ]; then
  echo "error: no CMakeLists.txt in repo root yet" >&2
  exit 1
fi

mkdir -p build_web
emcmake cmake -S . -B build_web -DCMAKE_BUILD_TYPE=Release
cmake --build build_web --config Release
echo "web build written to build_web/ — serve it with tools/serve.sh"

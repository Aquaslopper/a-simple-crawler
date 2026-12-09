#!/usr/bin/env bash
set -euo pipefail
# Install Raylib + Emscripten if missing. Idempotent, best-effort.
need_apt=0
for cmd in cmake g++; do
  if ! command -v "$cmd" >/dev/null 2>&1; then
    echo "missing: $cmd"
    need_apt=1
  fi
done
if [ "$need_apt" -eq 1 ] && command -v apt-get >/dev/null 2>&1; then
  sudo apt-get update && sudo apt-get install -y cmake g++ pkg-config
fi
if ! command -v emcc >/dev/null 2>&1; then
  echo "missing: emcc (Emscripten)"
  if [ ! -d "$HOME/.emsdk" ]; then
    git clone --depth 1 https://github.com/emscripten-core/emsdk.git "$HOME/.emsdk"
  fi
  "$HOME/.emsdk/emsdk" install latest
  "$HOME/.emsdk/emsdk" activate latest
  echo "add to PATH: source \"$HOME/.emsdk/emsdk_env.sh\""
fi
if ! pkg-config --exists raylib 2>/dev/null; then
  echo "missing: raylib (pkg-config)"
  echo "install via apt (sudo apt-get install libraylib-dev) or clone https://github.com/raysan5/raylib and build with cmake"
fi
echo "deps check done"

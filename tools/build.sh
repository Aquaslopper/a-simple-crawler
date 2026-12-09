#!/usr/bin/env bash
set -euo pipefail
# Configure + build native EXE via CMake.
if [ ! -f CMakeLists.txt ]; then
  echo "error: no CMakeLists.txt in repo root yet" >&2
  exit 1
fi
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release

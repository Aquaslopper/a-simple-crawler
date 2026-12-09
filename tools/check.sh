#!/usr/bin/env bash
set -euo pipefail
# Lightweight validation only: syntax check + build. No test suite.
if [ -d src ]; then
  for f in src/*.cpp; do
    [ -e "$f" ] || continue
    echo "syntax: $f"
    g++ -fsyntax-only -std=c++17 "$f"
  done
elif [ -f main.cpp ]; then
  echo "syntax: main.cpp"
  g++ -fsyntax-only -std=c++17 main.cpp
else
  echo "no sources yet (expected src/main.cpp or main.cpp)"
fi
./tools/build.sh
echo "check ok"

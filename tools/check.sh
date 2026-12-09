#!/usr/bin/env bash
set -euo pipefail
# Verify sources without needing X11/OpenGL: each .cpp is compiled to an object
# file, which checks includes, symbols and types but performs no linking.
# This is the strongest verification available inside the arena sandbox.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh

if ! incl=$(raylib_include); then
  echo "error: raylib.h not found — run tools/fetch_deps.sh first" >&2
  exit 1
fi

mapfile -t files < <(sources)
if [ "${#files[@]}" -eq 0 ]; then
  echo "no sources yet (expected src/*.cpp)"
  exit 0
fi

out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT

fail=0
for f in "${files[@]}"; do
  printf 'compile: %s ... ' "$f"
  if g++ -c -std=c++17 -Wall -Wextra -I"$incl" "$f" -o "$out/$(basename "$f" .cpp).o"; then
    echo "ok"
  else
    echo "FAILED"
    fail=1
  fi
done

if [ "$fail" -ne 0 ]; then
  echo "check failed" >&2
  exit 1
fi
echo "check ok (headers only, nothing linked)"
missing=$(missing_native_graphics)
if [ -z "$missing" ]; then
  echo "native graphics present — tools/build.sh can link a real binary"
else
  echo "note: X11/GL absent, so a binary cannot be linked here (sources are still verified)"
fi

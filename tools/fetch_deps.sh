#!/usr/bin/env bash
set -euo pipefail
# Prepare dependencies, using only what the arena sandbox can reach:
# pypi.org for cmake, github.com for raylib. No sudo, no apt.
cd "$(dirname "$0")/.." || exit 1
. tools/env.sh
mkdir -p "$DEPS_DIR"

if have cmake; then
  echo "cmake: $(cmake --version | head -1)"
else
  echo "cmake: installing from pypi (apt is blocked here)"
  pip3 install --quiet --break-system-packages cmake
fi

# Headers are enough for tools/check.sh to verify sources. Linking a binary
# still needs X11/GL from the host machine.
if [ -f "$DEPS_DIR/raylib/src/raylib.h" ]; then
  echo "raylib headers: $DEPS_DIR/raylib (already fetched)"
else
  echo "raylib headers: cloning raylib 5.5 into $DEPS_DIR"
  git clone --depth 1 -q -b 5.5 https://github.com/raysan5/raylib.git "$DEPS_DIR/raylib"
  echo "raylib headers: done"
fi

# Emscripten ships from storage.googleapis.com, which this sandbox blocks.
if have emcc; then
  echo "emcc: $(emcc --version | head -1 | cut -c1-40)"
else
  echo "emcc: absent; not installable here (storage.googleapis.com unreachable)"
  echo "      the web build must be made on a host that can run the emsdk installer"
fi

missing=""
while read -r item; do
  [ -n "$item" ] && missing="${missing}${item}; "
done < <(missing_native_graphics)

if [ -n "$missing" ]; then
  echo "native graphics: missing ${missing%; }"
  echo "                 -> sources can be checked, but no binary can be linked or run here"
else
  echo "native graphics: available"
fi

echo "deps check done"

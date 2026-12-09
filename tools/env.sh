#!/usr/bin/env bash
# Shared environment detection. Sourced by the other helpers, never run directly.
# Describes what the arena.ai agent sandbox has and lacks:
#   network  : github.com, pypi.org, registry.npmjs.org only (apt is blocked)
#   graphics : no X11/OpenGL dev packages, no DISPLAY -> cannot link or run

# Fetched dependencies live outside the repo so nothing gets vendored.
DEPS_DIR="${DEPS_DIR:-$HOME/.cache/a-simple-crawler}"

have() { command -v "$1" >/dev/null 2>&1; }

# Directory holding raylib.h: fetched copy first, then a system pkg-config install.
raylib_include() {
  if [ -f "$DEPS_DIR/raylib/src/raylib.h" ]; then
    echo "$DEPS_DIR/raylib/src"
  elif have pkg-config && pkg-config --exists raylib; then
    pkg-config --cflags-only-I raylib | sed 's/^-I//'
  else
    return 1
  fi
}

# One item per line: what is missing to link a native graphical binary.
missing_native_graphics() {
  [ -e /usr/include/X11/Xlib.h ] || echo "X11 dev headers (libx11-dev)"
  [ -e /usr/include/GL/gl.h ] || echo "OpenGL dev headers (libgl1-mesa-dev)"
  ldconfig -p 2>/dev/null | grep -q 'libGL\.so' || echo "libGL.so runtime"
}

has_display() { [ -n "${DISPLAY:-}" ] || have xvfb-run; }

# All game sources; the project keeps them flat in src/.
sources() { find src -name '*.cpp' 2>/dev/null | sort; }

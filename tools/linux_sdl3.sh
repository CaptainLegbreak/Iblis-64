#!/bin/bash
# Builds SDL 3 for the Linux build (docs/LINUX.md, L6): the release CMakeLists.txt pins for Windows, as a static
# library, into PREFIX (tools/linux_build.sh's OUT/sdl3 by default). SDL loads X11, Wayland, ALSA, PulseAudio and
# PipeWire itself when the program runs; building needs their development headers for each one it is to support
# (Debian/Ubuntu: libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev libxfixes-dev libxss-dev
# libwayland-dev libxkbcommon-dev libasound2-dev libpulse-dev). SRC uses a local SDL source tree instead of cloning.
#
#     tools/linux_sdl3.sh PREFIX
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
PREFIX=$1
TAG=$(grep -o 'GIT_TAG release-[0-9.]*' "$ROOT/CMakeLists.txt" | head -1 | cut -d' ' -f2)
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT
SRC=${SRC:-}
if [ -z "$SRC" ]; then
  git clone -q --depth 1 --branch "$TAG" https://github.com/libsdl-org/SDL.git "$WORK/src"
  SRC=$WORK/src
fi
# Wayland and X11's test extension only when their headers are there
OPTS=(-DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_INSTALL_TESTS=OFF)
[ -f /usr/include/X11/extensions/XTest.h ] || OPTS+=(-DSDL_X11_XTEST=OFF)
[ -f /usr/include/wayland-client.h ] || OPTS+=(-DSDL_WAYLAND=OFF)
cmake -S "$SRC" -B "$WORK/build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang \
      -DCMAKE_INSTALL_PREFIX="$PREFIX" "${OPTS[@]}" > "$WORK/configure.log" || { cat "$WORK/configure.log"; exit 1; }
cmake --build "$WORK/build" > "$WORK/build.log" || { tail -30 "$WORK/build.log"; exit 1; }
cmake --install "$WORK/build" > /dev/null
echo "SDL $TAG in $PREFIX"

#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_DIR=${BUILD_DIR:-"$ROOT/build/arm64"}
BUILD_TYPE=${BUILD_TYPE:-RelWithDebInfo}
JOBS=${JOBS:-2}
X10_SYSROOT=${X10_SYSROOT:-"$ROOT/sysroot-x10"}

if [ ! -f "$ROOT/src/recomp/gen/recomp_dispatch.c" ]; then
    echo "Generated code is missing. Run ./scripts/prepare.sh /path/to/sh3.exe first." >&2
    exit 1
fi
if [ ! -d "$X10_SYSROOT/usr/include" ]; then
    echo "X10 sysroot not found at $X10_SYSROOT. See docs/BUILD.md or set X10_SYSROOT." >&2
    exit 1
fi

cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE="$ROOT/toolchain-aarch64.cmake" \
      -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
      -DX10_SYSROOT="$X10_SYSROOT"
cmake --build "$BUILD_DIR" --parallel "$JOBS"

BINARY=$BUILD_DIR/sh3
file "$BINARY"
if LC_ALL=C readelf --version-info "$BINARY" | grep -Eq 'GLIBC_2\.(3[7-9]|[4-9][0-9])'; then
    echo "Error: the binary requires glibc newer than 2.36." >&2
    exit 1
fi

if [ "${STRIP:-0}" = 1 ]; then
    cp "$BINARY" "$BINARY-stripped"
    aarch64-linux-gnu-strip --strip-unneeded "$BINARY-stripped"
    chmod 755 "$BINARY-stripped"
    file "$BINARY-stripped"
fi

echo "ARM64 build ready: $BINARY (glibc <= 2.36)"

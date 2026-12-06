#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILD_DIR=${BUILD_DIR:-"$ROOT/build/native"}
BUILD_TYPE=${BUILD_TYPE:-RelWithDebInfo}
JOBS=${JOBS:-2}

if [ ! -f "$ROOT/src/recomp/gen/recomp_dispatch.c" ]; then
    echo "Generated code is missing. Run ./scripts/prepare.sh /path/to/sh3.exe first." >&2
    exit 1
fi

cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
cmake --build "$BUILD_DIR" --parallel "$JOBS"
file "$BUILD_DIR/sh3"
echo "Native build ready: $BUILD_DIR/sh3"

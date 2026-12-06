#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
INPUT=${1:-}
if [ -z "$INPUT" ]; then
    echo "Usage: ./scripts/prepare.sh /path/to/sh3.exe-or-game-directory" >&2
    exit 1
fi
if [ -d "$INPUT" ]; then INPUT=$INPUT/sh3.exe; fi
if [ ! -f "$INPUT" ]; then
    echo "sh3.exe not found: $INPUT" >&2
    exit 1
fi
INPUT=$(CDPATH= cd -- "$(dirname -- "$INPUT")" && pwd)/$(basename -- "$INPUT")

SIZE=$(stat -c %s "$INPUT")
SHA1=$(sha1sum "$INPUT" | awk '{print $1}')
if [ "$SIZE" != 3338240 ] || [ "$SHA1" != aa2aca6dba19bf510c9c2e92eefdc15e98266581 ]; then
    echo "Unsupported sh3.exe. Expected 3338240 bytes and SHA-1 aa2aca6dba19bf510c9c2e92eefdc15e98266581." >&2
    exit 1
fi

mkdir -p "$ROOT/game"
if [ "$INPUT" != "$ROOT/game/sh3.exe" ]; then cp "$INPUT" "$ROOT/game/sh3.exe"; fi

if [ -f "$ROOT/src/recomp/gen/recomp_dispatch.c" ] && [ "${SH3_FORCE_REGEN:-0}" != 1 ]; then
    echo "Generated code already exists. Set SH3_FORCE_REGEN=1 to regenerate it."
    exit 0
fi

PYTHON=${PYTHON:-python3}
VENV=${SH3_VENV:-"$ROOT/.venv"}
if [ ! -x "$VENV/bin/python3" ]; then "$PYTHON" -m venv "$VENV"; fi
"$VENV/bin/python3" -m pip install -r "$ROOT/requirements.txt"
mkdir -p "$ROOT/src/recomp/gen"
SH3_PYTHON="$VENV/bin/python3" "$ROOT/tools/regen.sh"
echo "Generated code is ready in src/recomp/gen/."

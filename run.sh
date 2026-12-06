#!/usr/bin/env bash
set -euo pipefail

if [ $# -lt 1 ]; then
    echo "Usage: $0 <DayDir> [debug|release]" >&2
    exit 1
fi

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DAY="${1%/}"
CONFIG="${2:-release}"

if [ ! -d "$ROOT/$DAY" ]; then
    echo "Directory '$DAY' not found" >&2
    exit 1
fi

case "$(uname -s)" in
    Darwin) PREMAKE="$ROOT/Premake/macOS/premake5" ;;
    *)      PREMAKE="$ROOT/Premake/Linux/premake5" ;;
esac

cd "$ROOT"
"$PREMAKE" --day="$DAY" gmake2
make -C "build/$DAY" config="$CONFIG" -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu)"

case "$CONFIG" in
    debug) CFG_DIR="Debug" ;;
    *)     CFG_DIR="Release" ;;
esac

cd "$ROOT/$DAY"
"$ROOT/bin/$CFG_DIR/$DAY/$DAY"

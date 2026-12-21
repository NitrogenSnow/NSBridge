#!/bin/sh
. "$(dirname "$0")/common-x86_64.sh"
exec "$DEVECO_LLVM/bin/llvm-readelf.exe" "$@"

#!/bin/sh
# OHOS x86_64 C++ compiler wrapper for the FFmpeg cross build.
. "$(dirname "$0")/common-x86_64.sh"

exec "$DEVECO_LLVM/bin/clang++.exe" \
    --target=x86_64-linux-ohos \
    --gcc-toolchain="$DEVECO_LLVM" \
    --sysroot="$DEVECO_SDK_NATIVE/sysroot" \
    -D__MUSL__ \
    -fPIC \
    "$@"

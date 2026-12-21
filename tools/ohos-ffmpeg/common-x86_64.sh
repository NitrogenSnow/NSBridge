#!/bin/sh
# Shared OpenHarmony x86_64 toolchain lookup for the FFmpeg cross-build wrappers.
if [ -z "${DEVECO_HOME:-}" ]; then
    echo "DEVECO_HOME is not set. Export it to the DevEco Studio installation directory." >&2
    exit 1
fi

DEVECO_SDK_NATIVE="$DEVECO_HOME/sdk/default/openharmony/native"
DEVECO_LLVM="$DEVECO_SDK_NATIVE/llvm"

if [ ! -f "$DEVECO_LLVM/bin/clang.exe" ]; then
    echo "OHOS clang was not found under $DEVECO_LLVM/bin/clang.exe" >&2
    exit 1
fi

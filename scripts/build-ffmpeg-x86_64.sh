#!/bin/sh
# Build and install FFmpeg 8.1.2 for OpenHarmony x86_64 (run inside an MSYS2 shell).
set -e

if [ -z "${NSBRIDGE_WORKSPACE:-}" ]; then
    echo "NSBRIDGE_WORKSPACE is not set (use an MSYS2 POSIX path to the build workspace)." >&2
    exit 1
fi
if [ -z "${DEVECO_HOME:-}" ]; then
    echo "DEVECO_HOME is not set (use the DevEco Studio installation directory)." >&2
    exit 1
fi

export MSYSTEM=MINGW64
export PATH="/mingw64/bin:/usr/bin:$PATH"

cd "$NSBRIDGE_WORKSPACE/build/ffmpeg-x86_64"
make -j"${JOBS:-6}"
make install

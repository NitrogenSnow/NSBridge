#!/bin/sh
# Configure FFmpeg 8.1.2 for OpenHarmony x86_64 (run inside an MSYS2 shell).
set -e

REPO_ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)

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

SRC="$NSBRIDGE_WORKSPACE/ffmpeg-8.1.2"
BUILD="$NSBRIDGE_WORKSPACE/build/ffmpeg-x86_64"
PREFIX_POSIX="$NSBRIDGE_WORKSPACE/ohos-deps/x86_64/ffmpeg"
WRAP="$REPO_ROOT/tools/ohos-ffmpeg"

if [ ! -f "$SRC/configure" ]; then
    echo "FFmpeg source not found at $SRC/configure" >&2
    exit 1
fi
if ! command -v cygpath >/dev/null 2>&1; then
    echo "cygpath is required; run this script inside MSYS2." >&2
    exit 1
fi

PREFIX=$(cygpath -m "$PREFIX_POSIX")

mkdir -p "$BUILD"
cd "$BUILD"

sh "$SRC/configure" \
    --prefix="$PREFIX" \
    --target-os=linux \
    --arch=x86_64 \
    --enable-cross-compile \
    --host-cc=/mingw64/bin/gcc \
    --cc="$WRAP/cc-x86_64.sh" \
    --cxx="$WRAP/cxx-x86_64.sh" \
    --ar="$WRAP/ar-x86_64.sh" \
    --ranlib="$WRAP/ranlib-x86_64.sh" \
    --nm="$WRAP/nm-x86_64.sh" \
    --strip="$WRAP/strip-x86_64.sh" \
    --pkg-config=/mingw64/bin/pkg-config \
    --disable-programs \
    --disable-doc \
    --disable-avdevice \
    --disable-avfilter \
    --disable-network \
    --disable-autodetect \
    --disable-encoders \
    --disable-muxers \
    --disable-hwaccels \
    --disable-debug \
    --disable-stripping \
    --enable-static \
    --disable-shared \
    --enable-pic \
    --enable-protocol=file \
    "$@"

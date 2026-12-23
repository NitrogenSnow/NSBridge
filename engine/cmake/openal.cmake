# GeneralsX @build fbraz 24/02/2026
# GeneralsX @bugfix fbraz 10/03/2026 Use FetchContent for ALL platforms (macOS, Linux, Windows)
# OpenAL audio library via FetchContent (openal-soft v1.24.2)
#
# On Linux, openal-soft is managed via vcpkg (see vcpkg.json). The vcpkg build compiles
# openal-soft with ALSA-only backend (no PipeWire, no PulseAudio), which avoids a SIGSEGV
# crash in the system libopenal1 1.25.1 Debian package. find_package(OpenAL) picks up the
# vcpkg-installed version automatically when the vcpkg toolchain is active.
#
# On macOS, CMake's FindOpenAL prefers Apple's deprecated OpenAL.framework which uses
# <OpenAL/al.h> instead of the standard <AL/al.h> expected by the Linux-compatible code.
# Prefer openal-soft (brew install openal-soft) which matches the Linux layout.
# Strategy: FetchContent for ALL platforms -- no Homebrew/system detection.
# - macOS:   CoreAudio backend. Compiled natively (arm64 on Apple Silicon).
#            Apple's deprecated OpenAL.framework is avoided -- it uses <OpenAL/al.h>
#            which is incompatible with the standard <AL/al.h> used throughout the codebase.
#            Homebrew openal-soft was unreliable: Intel Homebrew (/usr/local) installs
#            x86_64-only binaries that fail to link against native arm64 builds.
# - Linux:   ALSA/PipeWire backend.
# - Windows: WASAPI backend (modern, low-latency).
#
# FetchContent_MakeAvailable is idempotent: safe to include from multiple CMakeLists.
# Callers guard with: if(NOT TARGET OpenAL::OpenAL) find_package... endif()
#
# Reference: jmarshall OpenAL implementation uses <AL/al.h> throughout.

if(SAGE_USE_OPENAL)
    message(STATUS "Configuring OpenAL Soft (v1.24.2) with FetchContent...")

    include(FetchContent)

    FetchContent_Declare(
        openal_soft
        URL "https://github.com/kcat/openal-soft/archive/refs/tags/1.24.2.tar.gz"
        URL_HASH "SHA256=7efd383d70508587fbc146e4c508771a2235a5fc8ae05bf6fe721c20a348bd7c"
    )

    # Minimal build: no utilities, examples, or tests
    set(ALSOFT_INSTALL_RUNTIME_LIBS  ON  CACHE BOOL "Install runtime libs" FORCE)
    set(ALSOFT_EXAMPLES              OFF CACHE BOOL "Build examples"       FORCE)
    set(ALSOFT_TESTS                 OFF CACHE BOOL "Build tests"          FORCE)
    set(ALSOFT_UTILS                 OFF CACHE BOOL "Build utils"          FORCE)
    set(ALSOFT_NO_CONFIG_UTIL        ON  CACHE BOOL "Disable config util"  FORCE)

    if(WIN32)
        # Windows: WASAPI is the modern low-latency audio API
        set(ALSOFT_REQUIRE_WASAPI ON CACHE BOOL "Require WASAPI backend on Windows" FORCE)
    endif()

    if(OHOS)
        # GeneralsX @feature OHOS port 22/12/2026 Real OHOS audio. OpenAL Soft has
        # no OHOS-native backend, but SDL3 does: its OHAudio driver talks to
        # OH_AudioRenderer. Enable OpenAL Soft's SDL3 backend, which drives that
        # same SDL audio subsystem (the window/input libSDL3.so is already
        # packaged with the HAP). OpenAL excludes Null from default backend
        # selection, so SDL3 must open; if it cannot, alcOpenDevice fails and the
        # engine turns audio off instead of pretending to output sound.
        #
        # OpenAL's top-level CMakeLists calls find_package(SDL3). SDL3 itself is
        # built earlier in this same CMake project by FetchContent, which already
        # defines SDL3::SDL3. The build-tree SDL3Config.cmake includes export()-
        # generated target files that CMake refuses to include() twice in one
        # project, so point find_package at the tiny wrapper next to this file:
        # it only reports the already-defined target and sets SDL3_FOUND.
        if(NOT TARGET SDL3::SDL3)
            message(FATAL_ERROR "OHOS OpenAL SDL3 backend needs SDL3 (SAGE_USE_SDL3=ON)")
        endif()
        set(SDL3_DIR "${CMAKE_CURRENT_LIST_DIR}/ohos-sdl3" CACHE PATH
            "SDL3 package config wrapper for the OHOS OpenAL SDL3 backend" FORCE)
        set(LIBTYPE STATIC CACHE STRING "OpenAL library type" FORCE)
        # Linked directly into libmain.so; the install/export rules would only
        # fail CMake generation (SDL3::SDL3 is not in OpenAL's export set).
        set(ALSOFT_INSTALL OFF CACHE BOOL "Do not install OpenAL on OHOS" FORCE)
        set(ALSOFT_DLOPEN OFF CACHE BOOL "Disable dlopen on OHOS" FORCE)
        foreach(_alsoft_backend
                PIPEWIRE PULSEAUDIO ALSA OSS SOLARIS SNDIO WINMM DSOUND WASAPI
                OTHERIO JACK COREAUDIO OBOE OPENSL PORTAUDIO SDL2 WAVE)
            set(ALSOFT_BACKEND_${_alsoft_backend} OFF CACHE BOOL
                "Disable ${_alsoft_backend} backend on OHOS" FORCE)
        endforeach()
        set(ALSOFT_BACKEND_SDL3 ON CACHE BOOL "Use SDL3 audio backend on OHOS" FORCE)
    endif()

    FetchContent_MakeAvailable(openal_soft)

    # Force the vendored fmt 11.1.1 headers ahead of any system include dirs.
    # A Homebrew fmt (e.g. 12.x at /opt/homebrew/include) earlier on the include
    # path makes openal sources compile against fmt::v12 inline-namespace headers
    # while linking the vendored v11 static lib -> unresolved fmt::v12 symbols.
    foreach(_alsoft_tgt OpenAL alsoft.common alsoft.excommon)
        if(TARGET ${_alsoft_tgt})
            target_include_directories(${_alsoft_tgt} BEFORE PRIVATE
                "${openal_soft_SOURCE_DIR}/fmt-11.1.1/include")
        endif()
    endforeach()

    # openal-soft FetchContent creates the OpenAL::OpenAL imported target
    message(STATUS "OpenAL Soft configured: target OpenAL::OpenAL available")
endif()

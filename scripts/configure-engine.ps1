param(
    [ValidateSet("x86_64", "arm64-v8a")]
    [string]$Arch = "x86_64",
    [string]$WorkspaceRoot = "",
    [string]$DevEcoHome = "",
    [string]$Log = "",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"
$env:GIT_TERMINAL_PROMPT = "0"
$env:GIT_NO_LAZY_FETCH = "1"

$repoRoot = Split-Path -Parent $PSScriptRoot
$engineRoot = Join-Path $repoRoot "engine"

if (-not $WorkspaceRoot) { $WorkspaceRoot = $env:NSBRIDGE_WORKSPACE }
if (-not $WorkspaceRoot) { $WorkspaceRoot = Split-Path -Parent $repoRoot }
$WorkspaceRoot = [System.IO.Path]::GetFullPath($WorkspaceRoot)

if (-not $DevEcoHome) { $DevEcoHome = $env:DEVECO_HOME }
if (-not $DevEcoHome) {
    throw "Specify -DevEcoHome or set DEVECO_HOME to the DevEco Studio installation directory."
}
$DevEcoHome = [System.IO.Path]::GetFullPath($DevEcoHome)

$buildRoot = Join-Path $WorkspaceRoot "build"
$build = Join-Path $buildRoot "engine-$Arch"
$deps = Join-Path $WorkspaceRoot "ohos-deps\$Arch"
$ffmpeg = Join-Path $deps "ffmpeg"
$cmakeConfig = Join-Path $repoRoot "scripts\cmake"
if (-not $Log) { $Log = Join-Path $WorkspaceRoot "logs\configure-engine-$Arch.log" }

$nativeSdk = Join-Path $DevEcoHome "sdk\default\openharmony\native"
$cmake = Join-Path $nativeSdk "build-tools\cmake\bin\cmake.exe"
$ninja = Join-Path $nativeSdk "build-tools\cmake\bin\ninja.exe"
$toolchain = Join-Path $nativeSdk "build\cmake\ohos.toolchain.cmake"

$required = [ordered]@{
    "engine CMakeLists.txt"       = Join-Path $engineRoot "CMakeLists.txt"
    "FFmpeg libavformat.a"        = Join-Path $ffmpeg "lib\libavformat.a"
    "FreeType CMake package"      = Join-Path $deps "lib\cmake\freetype"
    "curl CMake package"          = Join-Path $deps "lib\cmake\CURL"
    "CMake executable"            = $cmake
    "Ninja executable"            = $ninja
    "OHOS toolchain file"         = $toolchain
    "SDL3 source"                 = Join-Path (Join-Path $WorkspaceRoot "SDL3") "CMakeLists.txt"
    "SDL_image source"            = Join-Path (Join-Path $WorkspaceRoot "SDL_image") "CMakeLists.txt"
    "GameSpy source"              = Join-Path (Join-Path $WorkspaceRoot "deps\gamespy-src") "CMakeLists.txt"
    "LZHL source"                 = Join-Path $WorkspaceRoot "deps\lzhl-src\CompLibHeader"
    "OpenAL Soft source"          = Join-Path (Join-Path $WorkspaceRoot "openal-soft-1.24.2") "CMakeLists.txt"
    "GLM header"                  = Join-Path $WorkspaceRoot "glm\glm\glm.hpp"
    "GLI header"                  = Join-Path $WorkspaceRoot "gli-g-truc\gli\gli.hpp"
    "DXVK native headers"         = Join-Path (Join-Path $WorkspaceRoot "dxvk-headers") "include\native\directx\d3d8.h"
    "GLM CMake config"            = Join-Path $cmakeConfig "glmConfig.cmake"
    "GLI CMake config"            = Join-Path $cmakeConfig "gliConfig.cmake"
}

$missing = @()
foreach ($entry in $required.GetEnumerator()) {
    if (-not (Test-Path -LiteralPath $entry.Value)) {
        $missing += "$($entry.Key): $($entry.Value)"
    }
}
if ($missing.Count -gt 0) {
    throw ("Missing build prerequisites under workspace ${WorkspaceRoot}:`n - " + ($missing -join "`n - "))
}

New-Item -ItemType Directory -Force -Path (Split-Path -Parent $Log) | Out-Null

if ($Clean) {
    $buildRootFull = [System.IO.Path]::GetFullPath($buildRoot)
    $resolved = [System.IO.Path]::GetFullPath($build)
    $prefix = $buildRootFull.TrimEnd('\', '/') + [System.IO.Path]::DirectorySeparatorChar
    if (-not $resolved.StartsWith($prefix, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "Refusing to remove unexpected build directory: $resolved"
    }
    if (Test-Path -LiteralPath $resolved) {
        Remove-Item -LiteralPath $resolved -Recurse -Force
    }
}
New-Item -ItemType Directory -Force -Path $build | Out-Null

$cmakeArgs = @(
    "-G", "Ninja",
    "-S", $engineRoot,
    "-B", $build,
    "-DCMAKE_MAKE_PROGRAM=$ninja",
    "-DCMAKE_TOOLCHAIN_FILE=$toolchain",
    "-DOHOS_ARCH=$Arch",
    "-DOHOS_STL=c++_shared",
    "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
    "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
    "-DCMAKE_POSITION_INDEPENDENT_CODE=ON",
    "-DCMAKE_PLATFORM_NO_VERSIONED_SONAME=1",
    "-DCMAKE_DISABLE_PRECOMPILE_HEADERS=ON",
    "-DCMAKE_FIND_PACKAGE_PREFER_CONFIG=ON",
    "-DFreetype_DIR=$deps\lib\cmake\freetype",
    "-DCURL_DIR=$deps\lib\cmake\CURL",
    "-Dglm_DIR=$cmakeConfig",
    "-Dgli_DIR=$cmakeConfig",
    "-DNSBRIDGE_DEPS_ROOT=$WorkspaceRoot",
    "-DSAGE_OHOS_DXVK_HEADERS_DIR=$WorkspaceRoot\dxvk-headers",
    "-DSAGE_USE_DX8=OFF",
    "-DSAGE_USE_SDL3=ON",
    "-DSAGE_USE_OPENAL=ON",
    "-DSAGE_USE_GLM=ON",
    "-DSAGE_USE_MOLTENVK=OFF",
    "-DSAGE_UPDATE_CHECK=OFF",
    "-DSAGE_USE_DETERMINISTIC_MATH=OFF",
    "-DSAGE_HIGH_FPS_SIM=OFF",
    "-DRTS_CRASHDUMP_ENABLE=OFF",
    "-DRTS_GAMEMEMORY_ENABLE=OFF",
    "-DRTS_BUILD_OPTION_FFMPEG=ON",
    "-DFFMPEG_OHOS_ROOT=$ffmpeg",
    "-DRTS_BUILD_OPTION_SAGE_PATCH=OFF",
    "-DRTS_BUILD_OPTION_ASAN=OFF",
    "-DRTS_BUILD_ZEROHOUR=ON",
    "-DRTS_BUILD_GENERALS=OFF",
    "-DRTS_BUILD_CORE_TOOLS=OFF",
    "-DRTS_BUILD_CORE_EXTRAS=OFF",
    "-DRTS_BUILD_ZEROHOUR_TOOLS=OFF",
    "-DRTS_BUILD_ZEROHOUR_EXTRAS=OFF",
    "-DRTS_BUILD_ZEROHOUR_DOCS=OFF",
    "-DRTS_BUILD_GENERALS_TOOLS=OFF",
    "-DRTS_BUILD_GENERALS_EXTRAS=OFF",
    "-DRTS_BUILD_GENERALS_DOCS=OFF",
    "-DFETCHCONTENT_SOURCE_DIR_SDL3=$WorkspaceRoot\SDL3",
    "-DFETCHCONTENT_SOURCE_DIR_SDL3_IMAGE=$WorkspaceRoot\SDL_image",
    "-DFETCHCONTENT_SOURCE_DIR_GAMESPY=$WorkspaceRoot\deps\gamespy-src",
    "-DFETCHCONTENT_SOURCE_DIR_LZHL=$WorkspaceRoot\deps\lzhl-src\CompLibHeader",
    "-DFETCHCONTENT_SOURCE_DIR_OPENAL_SOFT=$WorkspaceRoot\openal-soft-1.24.2",
    "-DSDL_OPENGLES=ON",
    "-DSDL_WAYLAND=OFF",
    "-DSDL_X11=OFF"
)

$previousErrorAction = $ErrorActionPreference
$ErrorActionPreference = "Continue"
$cmakeOutput = & $cmake @cmakeArgs 2>&1 | Out-String
$exitCode = $LASTEXITCODE
$ErrorActionPreference = $previousErrorAction
Set-Content -LiteralPath $Log -Value $cmakeOutput -Encoding UTF8
Write-Host $cmakeOutput
if ($exitCode -ne 0) {
    Write-Host "CMake configure failed with exit code $exitCode"
    Write-Host "Log: $Log"
    exit $exitCode
}
Write-Host "CMake configure succeeded. Log: $Log"

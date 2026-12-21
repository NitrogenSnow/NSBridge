param(
    [ValidateSet("x86_64", "arm64-v8a")]
    [string]$Arch = "x86_64",
    [int]$Jobs = 4,
    [string]$WorkspaceRoot = "",
    [string]$DevEcoHome = "",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
if (-not $WorkspaceRoot) { $WorkspaceRoot = $env:NSBRIDGE_WORKSPACE }
if (-not $WorkspaceRoot) { $WorkspaceRoot = Split-Path -Parent $repoRoot }
$WorkspaceRoot = [System.IO.Path]::GetFullPath($WorkspaceRoot)

if (-not $DevEcoHome) { $DevEcoHome = $env:DEVECO_HOME }
if (-not $DevEcoHome) {
    throw "Specify -DevEcoHome or set DEVECO_HOME to the DevEco Studio installation directory."
}
$DevEcoHome = [System.IO.Path]::GetFullPath($DevEcoHome)

$src = Join-Path $WorkspaceRoot "curl-8.13.0"
$buildRoot = Join-Path $WorkspaceRoot "build"
$build = Join-Path $buildRoot "curl-$Arch"
$prefix = Join-Path $WorkspaceRoot "ohos-deps\$Arch"

$nativeSdk = Join-Path $DevEcoHome "sdk\default\openharmony\native"
$cmake = Join-Path $nativeSdk "build-tools\cmake\bin\cmake.exe"
$ninja = Join-Path $nativeSdk "build-tools\cmake\bin\ninja.exe"
$toolchain = Join-Path $nativeSdk "build\cmake\ohos.toolchain.cmake"

if (-not (Test-Path -LiteralPath (Join-Path $src "CMakeLists.txt"))) {
    throw "curl source not found at $src"
}

if ($Clean) {
    $buildRootFull = [System.IO.Path]::GetFullPath($buildRoot)
    $resolved = [System.IO.Path]::GetFullPath($build)
    $prefixPath = $buildRootFull.TrimEnd('\', '/') + [System.IO.Path]::DirectorySeparatorChar
    if (-not $resolved.StartsWith($prefixPath, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "Refusing to remove unexpected build directory: $resolved"
    }
    if (Test-Path -LiteralPath $resolved) {
        Remove-Item -LiteralPath $resolved -Recurse -Force
    }
}
New-Item -ItemType Directory -Force -Path $build | Out-Null
New-Item -ItemType Directory -Force -Path $prefix | Out-Null

$cmakeArgs = @(
    "-G", "Ninja",
    "-S", $src,
    "-B", $build,
    "-DCMAKE_MAKE_PROGRAM=$ninja",
    "-DCMAKE_TOOLCHAIN_FILE=$toolchain",
    "-DOHOS_ARCH=$Arch",
    "-DOHOS_STL=c++_shared",
    "-DCMAKE_BUILD_TYPE=Release",
    "-DCMAKE_INSTALL_PREFIX=$prefix",
    "-DCMAKE_POSITION_INDEPENDENT_CODE=ON",
    "-DCMAKE_FIND_PACKAGE_PREFER_CONFIG=ON",
    "-DBUILD_SHARED_LIBS=OFF",
    "-DBUILD_CURL_EXE=OFF",
    "-DBUILD_TESTING=OFF",
    "-DBUILD_EXAMPLES=OFF",
    "-DBUILD_LIBCURL_DOCS=OFF",
    "-DBUILD_MISC_DOCS=OFF",
    "-DCURL_USE_OPENSSL=OFF",
    "-DCURL_ENABLE_SSL=OFF",
    "-DCURL_USE_SCHANNEL=OFF",
    "-DCURL_USE_MBEDTLS=OFF",
    "-DCURL_USE_WOLFSSL=OFF",
    "-DCURL_USE_GNUTLS=OFF",
    "-DCURL_USE_LIBSSH2=OFF",
    "-DCURL_USE_LIBPSL=OFF",
    "-DCURL_USE_GSSAPI=OFF",
    "-DCURL_ZSTD=OFF",
    "-DCURL_BROTLI=OFF",
    "-DUSE_NGHTTP2=OFF",
    "-DUSE_LIBIDN2=OFF",
    "-DCURL_ZLIB=ON",
    "-DCURL_DISABLE_WEBSOCKETS=OFF",
    "-DHTTP_ONLY=ON",
    "-DCURL_DISABLE_LDAP=ON",
    "-DCURL_DISABLE_LDAPS=ON"
)

& $cmake @cmakeArgs
if ($LASTEXITCODE -ne 0) { throw "curl configure failed: $LASTEXITCODE" }

& $cmake --build $build --config Release --parallel $Jobs
if ($LASTEXITCODE -ne 0) { throw "curl build failed: $LASTEXITCODE" }

& $cmake --install $build --config Release
if ($LASTEXITCODE -ne 0) { throw "curl install failed: $LASTEXITCODE" }

Write-Host "curl build for $Arch completed."

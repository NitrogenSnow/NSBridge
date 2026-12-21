param(
    [ValidateSet("x86_64", "arm64-v8a")]
    [string]$Arch = "x86_64",
    [string]$WorkspaceRoot = "",
    [string]$DevEcoHome = ""
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$appRoot = Join-Path $repoRoot "ohos-app"

if (-not $WorkspaceRoot) { $WorkspaceRoot = $env:NSBRIDGE_WORKSPACE }
if (-not $WorkspaceRoot) { $WorkspaceRoot = Split-Path -Parent $repoRoot }
$WorkspaceRoot = [System.IO.Path]::GetFullPath($WorkspaceRoot)

if (-not $DevEcoHome) { $DevEcoHome = $env:DEVECO_HOME }
if (-not $DevEcoHome) {
    throw "Specify -DevEcoHome or set DEVECO_HOME to the DevEco Studio installation directory."
}
$DevEcoHome = [System.IO.Path]::GetFullPath($DevEcoHome)

$build = Join-Path $WorkspaceRoot "build\engine-$Arch"
$dest = Join-Path $appRoot "entry\libs\$Arch"
$sdkLlvm = Join-Path $DevEcoHome "sdk\default\openharmony\native\llvm\lib"
$triple = if ($Arch -eq "x86_64") { "x86_64-linux-ohos" } else { "aarch64-linux-ohos" }

$sources = [ordered]@{
    "libmain.so"       = "$build\GeneralsMD\Code\Main\libmain.so"
    "libSDL3.so"       = "$build\_deps\sdl3-build\libSDL3.so"
    "libSDL3_image.so" = "$build\_deps\sdl3_image-build\libSDL3_image.so"
    "libgamespy.so"    = "$build\libgamespy.so"
    "libc++_shared.so" = "$sdkLlvm\$triple\libc++_shared.so"
}

foreach ($entry in $sources.GetEnumerator()) {
    if (-not (Test-Path -LiteralPath $entry.Value -PathType Leaf)) {
        throw "Missing built library $($entry.Key): $($entry.Value)"
    }
}

$resolvedDest = [System.IO.Path]::GetFullPath($dest)
$expectedRoot = [System.IO.Path]::GetFullPath((Join-Path $appRoot "entry\libs"))
if (-not ($resolvedDest.StartsWith($expectedRoot, [System.StringComparison]::OrdinalIgnoreCase))) {
    throw "Refusing to write outside the HAP project libs directory: $resolvedDest"
}

New-Item -ItemType Directory -Force -Path $dest | Out-Null
# Remove stale libraries from an earlier engine build in this ABI directory.
Get-ChildItem -LiteralPath $dest -File -Filter "*.so" -ErrorAction SilentlyContinue | Remove-Item -Force

foreach ($entry in $sources.GetEnumerator()) {
    $target = Join-Path $dest $entry.Key
    Copy-Item -LiteralPath $entry.Value -Destination $target -Force
    $item = Get-Item -LiteralPath $target
    Write-Host ("synced {0,-18} {1,10} bytes -> {2}" -f $entry.Key, $item.Length, $target)
}

Write-Host "Engine libraries for $Arch are in $dest"

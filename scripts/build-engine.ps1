param(
    [ValidateSet("x86_64", "arm64-v8a")]
    [string]$Arch = "x86_64",
    [string]$Target = "z_generals",
    [int]$Jobs = 4,
    [string]$WorkspaceRoot = "",
    [string]$DevEcoHome = "",
    [string]$Log = ""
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

$build = Join-Path $WorkspaceRoot "build\engine-$Arch"
if (-not $Log) { $Log = Join-Path $WorkspaceRoot "logs\build-engine-$Arch-$Target.log" }

$cmake = Join-Path $DevEcoHome "sdk\default\openharmony\native\build-tools\cmake\bin\cmake.exe"
if (-not (Test-Path -LiteralPath $cmake)) {
    throw "CMake was not found in the DevEco Studio SDK: $cmake"
}
if (-not (Test-Path -LiteralPath (Join-Path $build "build.ninja"))) {
    throw "Engine build is not configured at $build. Run configure-engine.ps1 first."
}

New-Item -ItemType Directory -Force -Path (Split-Path -Parent $Log) | Out-Null

$previousErrorAction = $ErrorActionPreference
$ErrorActionPreference = "Continue"
$output = & $cmake --build $build --target $Target --parallel $Jobs 2>&1 | Out-String -Width 4096
$exitCode = $LASTEXITCODE
$ErrorActionPreference = $previousErrorAction

Set-Content -LiteralPath $Log -Value $output -Encoding UTF8
$lines = $output -split "`r?`n"

if ($exitCode -ne 0) {
    Write-Host "Build failed with exit code $exitCode. Log: $Log"
    Write-Host "---- diagnostics ----"
    $lines | Where-Object { $_ -match 'error:|FAILED:|fatal error|undefined reference|ninja: build stopped|CMake Error' } | Select-Object -Last 120 | ForEach-Object { Write-Host $_ }
    Write-Host "---- tail ----"
    $lines | Select-Object -Last 50 | ForEach-Object { Write-Host $_ }
    exit $exitCode
}

Write-Host "Build succeeded. Log: $Log"
$lines | Select-Object -Last 25 | ForEach-Object { Write-Host $_ }

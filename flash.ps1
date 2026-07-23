# ==============================================
# MSPM0G3507 OpenOCD Flash Script
# 使用内置 ti_mspm0_launchpad.cfg
# ==============================================
param(
    [ValidateSet("Debug", "Release", "MinSizeRel")]
    [string]$BuildType = "Debug"
)

$ErrorActionPreference = "Stop"
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$ElfFile  = Join-Path $ScriptDir "build" $BuildType "car.elf"

if (-not (Test-Path $ElfFile)) {
    Write-Error "ELF not found: $ElfFile"
    exit 1
}

$OpenOcd = (Get-Command openocd -ErrorAction SilentlyContinue).Source
if (-not $OpenOcd) {
    Write-Error "openocd not in PATH"
    exit 1
}
$OcdDir = Split-Path (Split-Path $OpenOcd)
$ScriptsDir = Join-Path $OcdDir "openocd\scripts"

Write-Host "OpenOCD: $OpenOcd"
Write-Host "ELF:     $ElfFile"

# OpenOCD 用正斜杠
$ElfFile = $ElfFile.Replace('\', '/')

& $OpenOcd @(
    "-s", $ScriptsDir,
    "-f", "board/ti_mspm0_launchpad.cfg",
    "-c", "init",
    "-c", "reset halt",
    "-c", "program `"$ElfFile`" verify reset exit"
)

if ($LASTEXITCODE -eq 0) {
    Write-Host "Flash success!"
} else {
    Write-Host "Flash failed"
    exit $LASTEXITCODE
}

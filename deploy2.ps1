$ErrorActionPreference = "Stop"

$Build    = Join-Path $PSScriptRoot "build"
$Dist     = Join-Path $PSScriptRoot "dist"
$QtBin    = "C:\Qt\6.12.0\mingw_64\bin"
$MsysBin  = "C:\msys64\ucrt64\bin"
$GstSrc   = "C:\msys64\ucrt64\lib\gstreamer-1.0"

# EXE im Build-Ordner finden
$Exe = Join-Path $Build "Quappo.exe"

if (!(Test-Path $Exe)) {
    throw "Quappo.exe fehlt: $Exe"
}
if (!(Test-Path "$QtBin\windeployqt.exe")) {
    throw "windeployqt.exe nicht gefunden: $QtBin"
}
if (!(Test-Path $MsysBin)) {
    throw "MSYS2 bin nicht gefunden: $MsysBin"
}

# Distribution neu erstellen
if (Test-Path $Dist) {
    Remove-Item $Dist -Recurse -Force
}
New-Item -ItemType Directory -Path $Dist | Out-Null

Copy-Item $Exe $Dist

# Qt-DLLs und Qt-Plugins automatisch bereitstellen
& "$QtBin\windeployqt.exe" `
    --release `
    (Join-Path $Dist "Quappo.exe")

if ($LASTEXITCODE -ne 0) {
    throw "windeployqt fehlgeschlagen."
}

# MSYS2-DLLs ergänzen.
# Compiler-Runtimes aus Qt nicht überschreiben.
$Skip = @(
    "libstdc++-6.dll",
    "libgcc_s_seh-1.dll",
    "libwinpthread-1.dll"
)

Get-ChildItem $MsysBin -Filter "*.dll" -File |
    Where-Object { $_.Name -notin $Skip } |
    ForEach-Object {
        Copy-Item $_.FullName $Dist -Force
    }

# GStreamer-Plugins kopieren
if (Test-Path $GstSrc) {
    $GstDest = Join-Path $Dist "lib\gstreamer-1.0"

    New-Item -ItemType Directory -Path $GstDest -Force |
        Out-Null

    Copy-Item "$GstSrc\*" $GstDest -Recurse -Force
}
else {
    Write-Warning "GStreamer-Plugin-Ordner nicht gefunden: $GstSrc"
}

# Starter mit privaten Plugin-Pfaden
@'
@echo off
setlocal
set "APP=%~dp0"
set "PATH=%APP%;C:\Windows\System32;C:\Windows"
set "GST_PLUGIN_PATH=%APP%lib\gstreamer-1.0"
set "GST_PLUGIN_SYSTEM_PATH=%APP%lib\gstreamer-1.0"
set "GST_PLUGIN_SYSTEM_PATH_1_0=%APP%lib\gstreamer-1.0"
set "GST_REGISTRY=%LOCALAPPDATA%\Quappo\gst-registry.bin"
if not exist "%LOCALAPPDATA%\Quappo" mkdir "%LOCALAPPDATA%\Quappo"
"%APP%Quappo.exe" %*
'@ | Set-Content (Join-Path $Dist "Quappo.bat") -Encoding ASCII

Write-Host "Distribution erstellt: $Dist" -ForegroundColor Green
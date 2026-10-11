$ErrorActionPreference = "Stop"

# Anpassen, falls dein Build-Ordner anders heißt
$Build = ".\build"
#$MsysBin = "C:\msys64\mingw64\bin"
$MsysBin = "\msys64\ucrt64\lib\gstreamer-1.0"
#$MsysBin = "C:\msys64\ucrt64\bin"


if (!(Test-Path $Build)) {
    throw "Build-Ordner nicht gefunden: $Build"
}

if (!(Test-Path $MsysBin)) {
    throw "MSYS2-bin nicht gefunden: $MsysBin"
}

# Alle DLLs aus MSYS2 kopieren
$Dlls = Get-ChildItem $MsysBin -Filter "*.dll" -File

foreach ($Dll in $Dlls) {
    Copy-Item $Dll.FullName -Destination $Build -Force
}

# GStreamer-Plugins ebenfalls kopieren
$PluginSource = "C:\msys64\mingw64\lib\gstreamer-1.0"
$PluginDest = Join-Path $Build "lib\gstreamer-1.0"

if (Test-Path $PluginSource) {
    New-Item -ItemType Directory -Path $PluginDest -Force |
        Out-Null

    Copy-Item "$PluginSource\*" $PluginDest -Recurse -Force
}

Write-Host "$($Dlls.Count) DLLs nach $Build kopiert." -ForegroundColor Green
Write-Host "Fertig."
$env:Path = "C:\Qt\Tools\mingw1310_64\bin;$env:Path"

cmake -S . -B build `
  -G "MinGW Makefiles" `
  -DCMAKE_MAKE_PROGRAM="C:/Qt/Tools/mingw1310_64/bin/mingw32-make.exe" `
  -DCMAKE_C_COMPILER="C:/Qt/Tools/mingw1310_64/bin/gcc.exe" `
  -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe" `
  -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/mingw_64" `
  -DOpenCV_DIR="C:/msys64/ucrt64/lib/cmake/opencv5" `
  -DCMAKE_BUILD_TYPE=Release


 cmake --build build --parallel 4

  C:\Qt\6.12.0\mingw_64\bin\windeployqt.exe --release --compiler-runtime .\build\Quappo.exe






  $ErrorActionPreference = "Stop"

$deployDir = (Resolve-Path ".\build").Path
$exe = Join-Path $deployDir "Quappo.exe"

$qtBin = "C:\Qt\6.12.0\mingw_64\bin"
$mingwBin = "C:\Qt\Tools\mingw1310_64\bin"
$msysBin = "C:\msys64\ucrt64\bin"

# Qt-Abhängigkeiten bereitstellen
& "$qtBin\windeployqt.exe" --release --compiler-runtime $exe

if ($LASTEXITCODE -ne 0) {
    throw "windeployqt fehlgeschlagen"
}

# Bekannte Laufzeitverzeichnisse durchsuchen
$searchDirs = @($mingwBin, $msysBin)

# OpenCV- und zusätzliche Laufzeit-DLLs kopieren
$patterns = @(
    "libopencv_*.dll",
    "zlib1.dll",
    "libz*.dll",
    "libgcc_s_*.dll",
    "libstdc++-6.dll",
    "libwinpthread-1.dll",
    "libgomp-*.dll",
    "libjpeg*.dll",
    "libpng*.dll",
    "libtiff*.dll",
    "libwebp*.dll",
    "libtbb*.dll",
    "libopenjp2*.dll"
)

foreach ($dir in $searchDirs) {
    foreach ($pattern in $patterns) {
        Get-ChildItem -Path $dir -Filter $pattern -File -ErrorAction SilentlyContinue |
            Copy-Item -Destination $deployDir -Force
    }
}

Write-Host "DLLs kopiert. Ziel: $deployDir"
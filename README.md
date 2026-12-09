# Quappo – Gotta Track Them All

Quappo is an open-source C++ desktop application for tracking multiple objects in video files. It combines Qt 6 for the interface with OpenCV for image processing and object tracking.

![Quappo dashboard](screenshots/quappo.png)

## Features

- Play and navigate supported videos: `.mp4`, `.avi`, `.mkv`, and `.mov`
- Track multiple objects with configurable mask parameters
- HSV color filtering
- Median, Gaussian, opening, and closing filters
- Filter objects by size and background mode
- Process individual videos or all videos in a selected folder
- View and edit tracking coordinates in a table
- Manually set, protect, or delete coordinates
- Import and export tracking data as CSV
- Choose from multiple Qt interface styles
- Persist window, folder, tracker, and display settings

![Filter mask](screenshots/filter_mask.png)

## Requirements

- CMake 3.21 or newer
- A C++17-compatible compiler
- Qt 6:
  - Core
  - Gui
  - Widgets
  - Multimedia
  - MultimediaWidgets
- OpenCV >= 4
- Windows: a working Qt/OpenCV toolchain and the required runtime DLLs

### Windows Development Environment

The Windows build instructions assume:

- MinGW-w64 GCC
- Qt 6 installed
- OpenCV installed
- Toolchain in MSYS2 UCRT64 recommended

## Build on Linux

Configure:

```bash
cmake -S . -B build -DBUILD_TESTING=ON
```

Build:

```bash
cmake --build build --parallel
```

Run:

```bash
./build/bin/quappo
```

## Build on Windows

The following commands assume MSYS2 UCRT64 is installed at `C:/msys64/ucrt64`.

### Add Path

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;C:\Program Files\CMake\bin;$env:PATH"
```

### Configure

Replace the example Qt and OpenCV paths with your installations:

```powershell
cmake -S . -B build `
  -G "MinGW Makefiles" `
  "-DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe" `
  "-DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe" `
  "-DCMAKE_PREFIX_PATH=C:/path/to/Qt;C:/path/to/OpenCV" `
  "-DQt6_DIR=C:/path/to/Qt/lib/cmake/Qt6" `
  "-DOpenCV_DIR=C:/path/to/OpenCV/lib/cmake/opencv4" `
  -DBUILD_TESTING=ON `
  -DCMAKE_BUILD_TYPE=Release
```

Qt and OpenCV must have been built with the same compiler and architecture as the selected MinGW toolchain.

### Build

```powershell
cmake --build build --config Release --parallel
```

### Run

```powershell
.\build\bin\quappo.exe
```

## Deployment (installation of DLL dependencies)

To collect Qt, OpenCV, and MinGW runtime DLLs beside `quappo.exe`, configure the deployment paths in `CMakeLists.txt` if they differ from the defaults:

```cmake
set(QUAPPO_MINGW_BIN "C:/msys64/ucrt64/bin" CACHE PATH "MinGW binary directory")
set(QUAPPO_OPENCV_DLL_DIR "C:/msys64/ucrt64/bin" CACHE PATH "OpenCV DLL directory")
set(QUAPPO_QT_BIN "C:/msys64/ucrt64/bin" CACHE PATH "Qt binary directory")
```

Then configure deployment and build again:

```powershell
cmake -S . -B build `
  -G "MinGW Makefiles" `
  "-DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe" `
  "-DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe" `
  "-DCMAKE_PREFIX_PATH=C:/path/to/Qt;C:/path/to/OpenCV" `
  "-DQt6_DIR=C:/path/to/Qt/lib/cmake/Qt6" `
  "-DOpenCV_DIR=C:/path/to/OpenCV/lib/cmake/opencv4" `
  -DCMAKE_BUILD_TYPE=Release `
  -DQUAPPO_DEPLOY=ON

cmake --build build --config Release --parallel
```

Run the deployed executable:

```powershell
.\build\bin\quappo.exe
```

## Testing

Quappo uses GoogleTest and CTest for automated testing.

### Build Tests

```powershell
cmake --build build --target quappo_tests --config Release --parallel
```

### Run Tests

```powershell
ctest --test-dir build --output-on-failure
```

## Usage

1. Select a video folder or enter its path in the interface.
2. Choose a video from the list.
3. Configure HSV color bounds and optional filters in the mask settings.
4. Start tracking, pause it, or resume it from a selected table or video position.
5. Correct missing or inaccurate coordinates in the table view.
6. Export tracking data with `Save CSV`, or reload it with `Load CSV`.

The CSV export contains `frame` and `time` columns plus an `_x` and `_y` column for every sample or object ID:

```csv
frame,time,sample1_x,sample1_y,sample2_x,sample2_y
0,0.000000,123.4,87.2,248.1,190.5
```

## Project Structure

```text
src/
  main.cpp          Application entry point and component wiring
  video_player.cpp  Video playback, frame control, and image output
  video_reader.cpp  Video file opening and frame reading
  gui/              Main window, mask window, and custom widgets
  mask/             HSV, morphology, size, and background configuration
  tracker/          Tracker worker and tracking logic
  table/            Datasets, samples, and CSV import/export

include/quappo/     Public C++ headers for Quappo components
ui/                 Qt Designer .ui files
resources/          Icons and embedded Qt styles
assets/             Icons and embedded Qt styles

assets/             Media used by project documentation

tests/
  CMakeLists.txt    Test configuration
  tracker/          Tracker tests
  table/            Dataset and CSV tests
  mask/             Mask tests
  fixtures/         Test data and shared test helpers
```

## Architecture

The `main()` function creates the central `Gui`, `Mask`, `VideoPlayer`, `Tracker`, and `Table` components and connects them through Qt signals and slots.

The GUI handles user input and coordinates the other components. Tracking work is separated from the interface through a worker/thread model.

The application uses C++17, Qt 6, and OpenCV. CMake builds the executable, while Qt Designer files and Qt resources provide the interface and embedded assets.

## Notes

- The CMake entry point writes the executable to `build/bin/quappo`.
- Supported video formats are configured in `src/gui/gui_main.cpp` with the filters `*.mp4`, `*.avi`, `*.mkv`, and `*.mov`.
- Window size, selected tracker, theme, and similar settings are persisted with `QSettings`.
- GoogleTest is fetched automatically by CMake when testing is enabled.
- Build artifacts and generated files should not be committed to the repository.

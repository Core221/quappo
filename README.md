# Quappo – Gotta Track Them All

Quappo is an open-source C++ desktop application for tracking multiple objects in video files. It combines Qt 6 for the interface with OpenCV for image processing and object tracking.

![Quappo dashboard](quappo.png)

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

![Filter mask](FilterMask.png)

## Requirements

- CMake 3.21 or newer
- A C++17-compatible compiler
- Qt 6:
  - Core
  - Gui
  - Widgets
  - Multimedia
  - MultimediaWidgets
- OpenCV
- Windows: a working Qt/OpenCV toolchain and the required runtime DLLs

On Windows, CMake copies runtime DLLs associated with imported targets into the output directory automatically.

## Build on Linux

```bash
cmake -S . -B build
cmake --build build --parallel
./build/bin/quappo
```

## Build on Windows

The Visual Studio generator can be used with an appropriate Qt and OpenCV installation:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\build\bin\Release\quappo.exe
```

A prebuilt Windows version may be available in the `build/` directory. The exact executable layout depends on the installed Qt and OpenCV build configuration.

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
ui/                 Qt Designer `.ui` files
resources/          Icons and embedded Qt styles
assets/             Media used by project documentation
```

## Architecture

The `main()` function creates the central `Gui`, `Mask`, `VideoPlayer`, `Tracker`, and `Table` components and connects them through Qt signals and slots. The GUI handles user input and coordinates the other components. Tracking work is separated from the interface through a worker/thread model.

The application uses C++17, Qt 6, and OpenCV. CMake builds the executable, while Qt Designer files and Qt resources provide the interface and embedded assets.

## Notes

- The CMake entry point writes the executable to `build/bin/quappo`.
- Supported video formats are configured in `src/gui/gui_main.cpp` with the filters `*.mp4`, `*.avi`, `*.mkv`, and `*.mov`.
- Window size, selected tracker, theme, and similar settings are persisted with `QSettings`.

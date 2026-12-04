# Quappo – gonna track them all!

Quappo ist eine Desktop-Anwendung zum Verfolgen beliebig vieler Objekte in Videodateien. Das Projekt entstand aus privatem Interesse und ist nicht für kommerzielle Nutzung vorgesehen.

![Quappo Dashboard](quappo.png)

## Funktionen

- Wiedergabe und Navigation durch Videos (`.mp4`, `.avi`, `.mkv`, `.mov`)
- Tracking mehrerer Objekte mit konfigurierbaren Maskenparametern
- HSV-Farbfilterung sowie Median-, Gauß-, Opening- und Closing-Filter
- Zusätzliche Filterung anhand von Objektgröße und Hintergrundmodus
- Auswahl und Tracking einzelner oder aller Videos in einem Ordner
- Darstellung und Bearbeitung von Tracking-Koordinaten in einer Tabellenansicht
- Manuelles Setzen, Schreiben-Schutz und Löschen von Koordinaten
- Import und Export von Tracking-Daten als CSV
- Mehrere auswählbare Qt-Oberflächendesigns
- Speicherung von Fenster-, Ordner-, Tracker- und Darstellungseinstellungen

## Screenshots

![Quappo Dashboard](quappo.png)

![Quappo Tracking](assets/quappo_gotta_track_them_all.gif)

## Voraussetzungen

Für einen erfolgreichen Build werden benötigt:

- CMake 3.21 oder neuer
- Ein C++17-kompatibler Compiler
- Qt 6 mit den Komponenten `Core`, `Gui`, `Widgets`, `Multimedia` und `MultimediaWidgets`
- OpenCV
- Unter Windows: eine funktionierende Qt-/OpenCV-Toolchain und die benötigten Laufzeit-DLLs

Das CMake-Projekt kopiert auf Windows die von den importierten Zielen benötigten Laufzeit-DLLs automatisch in das Ausgabeverzeichnis.

## Build unter Linux

```bash
cmake -S . -B build
cmake --build build --parallel
./build/bin/quappo
```

## Build unter Windows

Die Ausführung unter Windows kann je nach installierter Toolchain beispielsweise über CMake mit dem Visual-Studio-Generator erfolgen:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\build\bin\Release\quappo.exe
```

Eine vorkompilierte Windows-Version befindet sich im Verzeichnis `build/`. Die genaue Programmausgabe hängt von der verwendeten Qt- und OpenCV-Build-Konfiguration ab.

## Verwendung

1. Einen Videoordner auswählen oder den Ordnerpfad in der Oberfläche eingeben.
2. Ein Video aus der Liste auswählen.
3. Über die Maskeneinstellungen HSV-Farbgrenzen und optional Filter konfigurieren.
4. Tracking starten, pausieren oder aus einer bestimmten Tabelle-/Videoposition fortsetzen.
5. Fehlende oder manuell zu korrigierende Koordinaten in der Tabellenansicht bearbeiten.
6. Die erfassten Daten mit `Save CSV` exportieren oder über `Load CSV` erneut laden.

Das Exportformat enthält `frame` und `time` sowie für jede Test-/Objekt-ID jeweils eine `_x`- und `_y`-Spalte:

```csv
frame,time,sample1_x,sample1_y,sample2_x,sample2_y
0,0.000000,123.4,87.2,248.1,190.5
```

## Projektstruktur

```text
src/
  main.cpp          Einstiegspunkt und Verbindung der Qt-Komponenten
  video_player.cpp  Video-Playback, Frame-Steuerung und Bildausgabe
  video_reader.cpp  Öffnen und Lesen von Videodateien
  gui/              Hauptfenster, Maskenfenster und benutzerdefinierte Widgets
  mask/             HSV-/Morphologie-/Größen- und Hintergrundkonfiguration
  tracker/          Tracker-Worker und Tracking-Logik
  table/            Datensätze, Samples und CSV-Import/-Export

include/quappo/     Öffentliche C++-Header zu den Quappo-Komponenten
ui/                 Qt Designer `.ui`-Dateien
resources/          Icons und eingebettete Qt-Stile
assets/             Medien für die Projekt-Dokumentation
```

## Architektur

Die `main()`-Funktion erstellt die zentralen Komponenten `Gui`, `Mask`, `VideoPlayer`, `Tracker` und `Table`. Diese werden über Qt-Signale und -Slots verbunden. Der `Gui` steuert Eingaben und Anzeige, `VideoPlayer` liefert Frames, `Mask` bereitet Maskeneinstellungen auf, `Tracker` verarbeitet Frames in Worker-Objekten und `Table` verwaltet Samples sowie Koordinaten und CSV-Daten.

Die Anwendung verwendet C++17, Qt 6 und OpenCV. Das Build-System ist CMake; die Benutzeroberfläche wird mit Qt-Designer-Dateien und Qt-Ressourcen erstellt.

## Hinweise

- Der aktuelle CMake-Einstiegspunkt erstellt die ausführbare Datei als `build/bin/quappo`.
- Unterstützte Videoformate werden in `src/gui/gui_main.cpp` über die Dateifilter `*.mp4`, `*.avi`, `*.mkv` und `*.mov` festgelegt.
- Einstellungen wie Fenstergröße, ausgewählter Tracker und Theme werden über `QSettings` gespeichert.

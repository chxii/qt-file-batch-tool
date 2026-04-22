# Qt File Batch Tool

A cross-platform desktop application for batch file operations, built with **Qt 6 / C++17**.

This is a demo project showcasing Qt/C++ GUI development patterns. The architecture is intentionally modular — each panel is an independent widget, making it straightforward to extend with new operation types, rule engines, or UI themes.

![screenshot](docs/screenshot.png)

## Features

- **Batch rename** — prefix, suffix, sequential numbering, regex find/replace
- **Batch move / copy** — to a destination folder with conflict detection
- **File filter** — glob patterns like `*.jpg;*.png` to narrow the file list
- **Live preview diff** — see old → new names before applying, conflicts highlighted in amber
- **Multithreaded execution** — operations run in a background thread with a progress bar
- **Undo** — reverse the last batch operation

## Tech Stack

| Component     | Technology                                                   |
| ------------- | ------------------------------------------------------------ |
| GUI framework | Qt 6.11, QWidgets                                            |
| Language      | C++17                                                        |
| Build system  | CMake 3.16+                                                  |
| File tree     | `QFileSystemModel` + `QTreeView` (Model/View architecture)   |
| Regex engine  | `QRegularExpression` with live validation                    |
| Threading     | `QThread` subclass with `progress` / `batchFinished` signals |
| Undo          | `QStack<QList<FileOperation>>`                               |
|               |                                                              |

## Build

```bash
# Requirements: Qt 6.x, CMake 3.16+, C++17 compiler
mkdir build 
cd build
cmake .. -DCMAKE_PREFIX_PATH="C:\Qt\6.11.0\msvc2022_64"
cmake --build . --config Release
```

Or open `CMakeLists.txt` directly in Qt Creator.

**Windows — copy Qt DLLs after build:**
```bash
C:\Qt\6.11.0\msvc2022_64\bin\windeployqt.exe .\Release\QtFileBatchTool.exe
```

## Usage

1. Click **Open Folder** in the left panel to browse a directory
2. Select files (Ctrl+click or Shift+click for multiple)
3. Choose an operation tab: **Rename**, **Move**, or **Copy**
4. Configure rules — the right panel updates the preview in real time
5. Click **▶ Apply** to execute; click **↩ Undo** to reverse

### Rename rules

| Field | Description |
|---|---|
| PREFIX | Text prepended to the base filename |
| SUFFIX | Text appended before the extension |
| NUMBERING | Auto-number files: `001`, `01`, or `1` style |
| REGEX FIND | Regular expression to match part of the filename, e.g. `IMG_(\d+)` |
| REGEX REPLACE | Replacement string; use `\1`, `\2` for capture groups, e.g. `photo_\1` |
| FILTER | Glob filter applied before preview, e.g. `*.jpg;*.png` |

## Project Structure

```
src/
├── main.cpp
├── MainWindow          — top-level window, assembles panels, manages undo stack
├── FileTreePanel       — dark sidebar: QFileSystemModel + QTreeView
├── OperationPanel      — center: Rename / Move / Copy tab widget
├── PreviewPanel        — right: live diff table with conflict highlighting
├── BatchWorker         — QThread subclass, emits progress + batchFinished
├── RenameRule.h        — plain data struct for rename parameters
└── FileOperation.h     — OperationType enum + FileOperation struct
```

## Extending

- **New operation type**: add a value to `OperationType`, a tab in `OperationPanel`, and a case in `BatchWorker::run()`
- **Custom rule engine**: replace or extend `RenameRule` and the `computeNewName()` logic in `PreviewPanel`
- **Different theme**: all colors are defined as stylesheet constants in each panel's `.cpp` file

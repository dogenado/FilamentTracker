# 3D Printing Filament Tracker

A desktop application for tracking 3D printing filament inventory, print settings, and costs.

## Overview

Manage your filament collection with complete inventory tracking, print settings management, and cost analysis.

## Two Interfaces

### Terminal App (Python)
- Lightweight, runs anywhere Python 3.6+ is installed
- Keyboard-driven interface
- No external dependencies

### GUI App (Qt)
- Native desktop application with modern interface
- Full feature parity with terminal app
- Cross-platform (Windows, macOS, Linux)

Both interfaces share the same database file (`filaments.db`).

## Installation

### Terminal App
```bash
python3 filament_tracker.py
```

### GUI App

**Ubuntu/Debian:**
```bash
sudo apt update
sudo apt install qt6-base-dev qt6-tools-dev cmake build-essential
```

**Fedora:**
```bash
sudo dnf install qt6-qtbase-devel qt6-qttools-devel cmake gcc-c++
```

**Arch Linux:**
```bash
sudo pacman -S qt6-base qt6-tools cmake
```

**macOS (Homebrew):**
```bash
brew install qt6 cmake
```

**Windows:**
- Download Qt6 from https://www.qt.io/download
- Install Visual Studio or MinGW compiler

**Build and Run:**
```bash
cd filament_tracker_qt
./build_qt.sh
./build/FilamentTrackerQt
```

## Features

| Feature | Terminal | GUI |
|---------|----------|-----|
| **Interface** | Text-based | Modern desktop |
| **Add Filaments** | ✅ Full form | ✅ Tabbed dialog |
| **Edit Filaments** | ✅ Full editing | ✅ Full editing |
| **Delete Filaments** | ✅ Yes | ✅ Yes |
| **Search** | ✅ Basic text | ✅ Advanced filters |
| **Cost Analysis** | ✅ Text tables | ✅ Charts (optional) |
| **Print Settings** | ✅ Full management | ✅ Full management |
| **Dependencies** | Python only | Qt6 required |

## Database

- **File**: `filaments.db` (SQLite)
- **Location**: Current directory (or app data on some systems)
- **Compatibility**: Fully compatible between terminal and GUI versions
- **Backup**: Simply copy the `filaments.db` file

## License

This project is released under [The Unlicense](https://unlicense.org/) - public domain dedication.

Free to use, modify, and distribute with no restrictions.
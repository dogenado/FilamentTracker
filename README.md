# 3D Printing Filament Tracker

A desktop application for tracking 3D printing filament inventory, print settings, and costs.

## What It Is

The Filament Tracker helps you manage your filament collection with:
- Filament inventory (brand, color, type, quantity)
- Print settings tracking (temperature, speed, retraction)
- Cost analysis and comparison
- Search and organization tools

## Two Interfaces Available

### Terminal App (Python)
- Lightweight, runs anywhere Python 3.6+ is installed
- Keyboard-driven interface
- No external dependencies

### GUI App (Qt)
- Native desktop application with modern interface
- Interactive charts and advanced search
- Cross-platform (Windows, macOS, Linux)

Both interfaces share the same database file.

## Installation

### Terminal App
```bash
# No installation needed - just run:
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

## GUI vs Terminal Differences

| Feature | Terminal | GUI |
|---------|----------|-----|
| Interface | Text-based | Modern desktop |
| Charts | Text tables | Interactive charts |
| Search | Basic text | Advanced filters |
| Dependencies | Python only | Qt6 required |
| Performance | Lightweight | Rich features |

## License

This project is released under [The Unlicense](https://unlicense.org/) - public domain dedication.

- Free to use, modify, and distribute
- No restrictions or requirements
- See UNLICENSE file for details
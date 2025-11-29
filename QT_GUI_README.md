# Filament Tracker Qt GUI

Native C++/Qt6 desktop application for 3D printing filament management.

## Quick Start

### Prerequisites
- Qt 6.0+
- CMake 3.16+
- C++17 compiler

### Install Dependencies

**Ubuntu/Debian:**
```bash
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

**macOS:**
```bash
brew install qt6 cmake
```

**Windows:**
- Install Qt6 from https://www.qt.io/download
- Install Visual Studio or MinGW

### Build and Run
```bash
cd filament_tracker_qt
./build_qt.sh
./build/FilamentTrackerQt
```

## Features

### Core Functionality
- **Filament Management**: Add, edit, delete filaments
- **Print Settings**: Complete print parameter tracking
- **Cost Analysis**: Track costs and compare values
- **Search**: Advanced filtering and search
- **Inventory**: Summary statistics and organization

### Interface
- **Tabbed Layout**: Filaments, Add, Cost Analysis, Inventory, Search
- **Data Tables**: Sortable, professional table views
- **Dialog Forms**: Organized input with validation
- **Real-time Updates**: Immediate data synchronization

### Print Settings Support
- Temperature settings (nozzle, bed)
- Print parameters (speed, layer height, infill)
- Extrusion multipliers and scaling factors
- Retraction settings
- Settings notes

### Database Integration
- SQLite database with Qt SQL integration
- Shared with terminal application (`filaments.db`)
- Automatic database migration
- Full data compatibility

## Architecture

```
filament_tracker_qt/
├── src/
│   ├── main.cpp              # Application entry
│   ├── mainwindow.h/.cpp     # Main window
│   ├── database.h/.cpp       # Database operations
│   ├── addfilamentdialog.h/.cpp  # Add/edit dialog
│   └── searchdialog.h/.cpp   # Search dialog
├── ui/                       # Qt Designer files
├── resources/                # Resources
└── CMakeLists.txt           # Build configuration
```

## Performance

- **Startup**: <1 second
- **Memory Usage**: ~25MB
- **Database**: Direct SQLite access
- **UI**: Native Qt performance

## Optional Features

### Qt Charts Support
Install Qt Charts for enhanced cost analysis visualizations:
```bash
# Ubuntu/Debian
sudo apt install qt6-charts-dev

# Fedora
sudo dnf install qt6-qtcharts-devel
```

## Troubleshooting

### Build Issues
```bash
# Check Qt6 installation
pkg-config --modversion Qt6

# Clean rebuild
rm -rf build
mkdir build && cd build
cmake .. && make
```

### Runtime Issues
```bash
# Check dependencies
ldd ./FilamentTrackerQt | grep "not found"

# Debug mode
QT_DEBUG_PLUGINS=1 ./FilamentTrackerQt
```

## License

Released under the Unlicense (public domain).
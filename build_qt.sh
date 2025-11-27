#!/bin/bash

# Build script for Filament Tracker Qt Application

set -e

echo "🧵 Building Filament Tracker Qt Application..."
echo "=============================================="

# Check if Qt6 is installed
if ! pkg-config --exists Qt6; then
    echo "❌ Qt6 not found. Please install Qt6 development packages:"
    echo ""
    echo "Ubuntu/Debian:"
    echo "  sudo apt install qt6-base-dev qt6-tools-dev cmake build-essential"
    echo ""
    echo "Fedora:"
    echo "  sudo dnf install qt6-qtbase-devel qt6-qttools-devel cmake gcc-c++"
    echo ""
    echo "Arch Linux:"
    echo "  sudo pacman -S qt6-base qt6-tools cmake"
    echo ""
    echo "macOS (with Homebrew):"
    echo "  brew install qt6 cmake"
    echo ""
    echo "Windows:"
    echo "  Download Qt6 from https://www.qt.io/download"
    exit 1
fi

echo "✅ Qt6 found"

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
    echo "❌ CMake not found. Please install CMake."
    exit 1
fi

echo "✅ CMake found"

# Navigate to project directory
cd filament_tracker_qt

echo ""
echo "🔨 Configuring CMake project..."

# Create build directory
mkdir -p build
cd build

# Configure CMake
echo "Running CMake configuration..."
cmake .. -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_PREFIX_PATH=$(pkg-config --variable=prefix Qt6) \
         -DCMAKE_INSTALL_PREFIX=./install

echo ""
echo "🔨 Building application..."
echo "This may take several minutes on first build..."

# Build the application
cmake --build . --config Release

echo ""
echo "✅ Build completed successfully!"
echo ""
echo "📁 Executable location: filament_tracker_qt/build/FilamentTrackerQt"
echo ""
echo "🚀 To run the application:"
echo "   ./filament_tracker_qt/build/FilamentTrackerQt"
echo ""
echo "💡 Or create a symlink for easier access:"
echo "   ln -sf \$(pwd)/FilamentTrackerQt ../filament_tracker_qt"
echo ""
echo "📖 See QT_GUI_README.md for detailed usage instructions"
echo ""
echo "🔧 To install system-wide (optional):"
echo "   sudo cmake --install . --config Release"

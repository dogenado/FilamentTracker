#!/bin/bash

# Filament Tracker Qt Build Script
# This script builds the Qt application for the current platform

set -e  # Exit on any error

echo "🔨 Building Filament Tracker Qt Application..."
echo "============================================="

# Check if we're in the right directory
if [ ! -f "CMakeLists.txt" ]; then
    echo "❌ Error: CMakeLists.txt not found. Please run this script from the filament_tracker_qt directory."
    exit 1
fi

# Create build directory
BUILD_DIR="build"
if [ -d "$BUILD_DIR" ]; then
    echo "🧹 Cleaning existing build directory..."
    rm -rf "$BUILD_DIR"
fi

echo "📁 Creating build directory..."
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Detect platform
PLATFORM=$(uname -s)
echo "🖥️  Detected platform: $PLATFORM"

# Configure with CMake based on platform
echo "⚙️  Configuring with CMake..."
case $PLATFORM in
    "Linux")
        # Check for Qt6 first, then Qt5
        if command -v qmake6 &> /dev/null; then
            echo "📦 Using Qt6..."
            cmake .. -DCMAKE_BUILD_TYPE=Release
        elif command -v qmake &> /dev/null; then
            echo "📦 Using Qt5..."
            cmake .. -DCMAKE_BUILD_TYPE=Release
        else
            echo "❌ Error: Qt not found. Please install Qt5 or Qt6 development packages."
            echo "   On Ubuntu/Debian: sudo apt install qtbase5-dev qttools5-dev-tools"
            echo "   On Fedora: sudo dnf install qt5-qtbase-devel qt5-qttools-devel"
            echo "   On Arch: sudo pacman -S qt5-base qt5-tools"
            exit 1
        fi
        ;;
    "Darwin")
        # macOS
        if command -v qmake &> /dev/null; then
            echo "📦 Using Qt on macOS..."
            cmake .. -DCMAKE_BUILD_TYPE=Release
        else
            echo "❌ Error: Qt not found. Please install Qt via Homebrew: brew install qt@5"
            exit 1
        fi
        ;;
    "MINGW"*|"CYGWIN"*|"MSYS"*)
        # Windows
        echo "📦 Using Qt on Windows..."
        cmake .. -DCMAKE_BUILD_TYPE=Release
        ;;
    *)
        echo "⚠️  Unknown platform: $PLATFORM"
        echo "🔄 Attempting generic CMake configuration..."
        cmake .. -DCMAKE_BUILD_TYPE=Release
        ;;
esac

# Build the application
echo "🔨 Building application..."
make -j$(nproc 2>/dev/null || echo 4)

# Check if build was successful
if [ $? -eq 0 ]; then
    echo ""
    echo "✅ Build completed successfully!"
    echo "============================================="
    
    # Find the executable
    EXECUTABLE_NAME="filament_tracker_qt"
    if [ -f "$EXECUTABLE_NAME" ]; then
        echo "🚀 Executable: $(pwd)/$EXECUTABLE_NAME"
        echo ""
        echo "🎯 To run the application:"
        echo "   cd $(pwd)"
        echo "   ./$EXECUTABLE_NAME"
        echo ""
        echo "📋 Note: The application will look for 'filaments.db' in the parent directory."
        echo "   Make sure the database file exists or run the terminal app first to create it."
    else
        echo "⚠️  Build completed but executable not found in expected location."
        echo "📁 Build directory contents:"
        ls -la
    fi
else
    echo "❌ Build failed!"
    exit 1
fi

echo ""
echo "🏁 Build script finished."
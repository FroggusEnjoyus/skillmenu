#!/bin/bash
set -e  # Exit on error

echo "=== Skillmenu Setup ==="

# Check for required tools
command -v cmake >/dev/null 2>&1 || { echo "Error: cmake not found. Install it first."; exit 1; }
command -v git >/dev/null 2>&1 || { echo "Error: git not found. Install it first."; exit 1; }

# Create external directory
mkdir -p external

# Clone ImGui if not present
if [ ! -d "external/imgui" ]; then
    echo "Cloning ImGui..."
    git clone --depth 1 --branch docking https://github.com/ocornut/imgui.git external/imgui
fi

# Clone nlohmann/json if not present
if [ ! -d "external/json" ]; then
    echo "Cloning nlohmann/json..."
    git clone --depth 1 https://github.com/nlohmann/json.git external/json
fi

# Install system dependencies
echo ""
echo "Checking system dependencies..."
if command -v apt-get >/dev/null 2>&1; then
    echo "Ubuntu/Debian detected"
    sudo apt-get update
    sudo apt-get install -y libsdl2-dev libsdl2-image-dev
elif command -v pacman >/dev/null 2>&1; then
    echo "Arch Linux detected"
    sudo pacman -S --needed sdl2 sdl2_image
elif command -v dnf >/dev/null 2>&1; then
    echo "Fedora detected"
    sudo dnf install SDL2-devel SDL2_image-devel
else
    echo "WARNING: Could not detect package manager."
    echo "Please manually install: SDL2, SDL2_image"
fi

# Build
echo ""
echo "Building..."
mkdir -p build
cd build
cmake ..
make -j$(nproc)
cd ..

echo ""
echo "=== Setup Complete! ==="
echo ""
echo "Run the GUI: ./build/bin/skillmenu-gui"
echo "Run the TUI: ./build/bin/skillmenu"

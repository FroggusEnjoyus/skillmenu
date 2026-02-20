#!/bin/bash
set -e  # Exit on error

echo "=== Skillmenu Setup ==="

# Check for required tools
command -v cmake >/dev/null 2>&1 || { echo "Error: cmake not found. Install it first."; exit 1; }
command -v git >/dev/null 2>&1 || { echo "Error: git not found. Install it first."; exit 1; }

# Create external directory
mkdir -p external

# Clone ImGui if not present
echo "Cloning ImGui..."
git submodule add -f https://github.com/ocornut/imgui.git external/imgui

# Install system dependencies
# echo ""
# echo "Checking system dependencies..."
# if command -v apt-get >/dev/null 2>&1; then
#     echo "Ubuntu/Debian detected"
#     sudo apt-get update
#     sudo apt-get install -y libsdl2-dev libsdl2-image-dev
# elif command -v pacman >/dev/null 2>&1; then
#     echo "Arch Linux detected"
#     sudo pacman -S --needed sdl2 sdl2_image
# elif command -v dnf >/dev/null 2>&1; then
#     echo "Fedora detected"
#     sudo dnf install SDL2-devel SDL2_image-devel
# else
#     echo "WARNING: Could not detect package manager."
#     echo "Please manually install: SDL2, SDL2_image"
# fi

# Build
echo ""
echo "Building..."
mkdir -p build
cd build
cmake ..
make -j$(nproc)
cd ..


echo "Making Test Guy..."
./build/bin/skillmenu init Testius\ Guyus


echo ""
echo "=== Setup Complete! ==="
echo ""
echo "Run the GUI: ./build/bin/skillmenu-gui"
echo "Run the TUI: ./build/bin/skillmenu"

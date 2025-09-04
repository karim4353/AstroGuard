#!/bin/bash

# Build script for AstroGuard firmware

# Set build directory
BUILD_DIR="build"

# Create build directory if it doesn't exist
mkdir -p $BUILD_DIR

# Navigate to build directory
cd $BUILD_DIR

# Run CMake to generate build files
cmake ..

# Build the firmware
make

# Check if build was successful
if [ $? -eq 0 ]; then
    echo "Build successful! Output: $BUILD_DIR/AstroGuard.elf"
else
    echo "Build failed!"
    exit 1
fi
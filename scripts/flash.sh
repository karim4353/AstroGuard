#!/bin/bash

# Flash script for AstroGuard firmware

# Set build directory and binary
BUILD_DIR="build"
BINARY="$BUILD_DIR/AstroGuard.bin"

# Check if binary exists
if [ ! -f "$BINARY" ]; then
    echo "Error: Firmware binary $BINARY not found!"
    exit 1
fi

# Flash firmware using OpenOCD (example for STM32)
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
    -c "program $BINARY verify reset exit 0x08000000"

# Check if flashing was successful
if [ $? -eq 0 ]; then
    echo "Flashing successful!"
else
    echo "Flashing failed!"
    exit 1
fi
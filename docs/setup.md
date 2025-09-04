# Setup Instructions for AstroGuard Development Environment

This document outlines the steps to set up the development environment for the AstroGuard project.

## Prerequisites
- **Operating System**: Linux (Ubuntu recommended), macOS, or Windows (with WSL2 for Windows users).
- **Hardware**: STM32 microcontroller (e.g., STM32F4 series) or equivalent space-grade hardware.
- **Tools**:
  - GCC ARM toolchain (`arm-none-eabi-gcc`)
  - CMake (>= 3.20)
  - FreeRTOS or Zephyr RTOS
  - STM32CubeIDE or VS Code with C/C++ extensions
  - OpenOCD or ST-Link for flashing and debugging
  - Python 3.8+ (for ML development in later sprints)

## Installation Steps
1. **Install GCC ARM Toolchain**:
   - Linux: `sudo apt-get install gcc-arm-none-eabi`
   - macOS: `brew install arm-none-eabi-gcc`
   - Windows: Download from [ARM Developer](https://developer.arm.com/downloads/-/gnu-rm).

2. **Install CMake**:
   - Linux: `sudo apt-get install cmake`
   - macOS: `brew install cmake`
   - Windows: Download from [CMake](https://cmake.org/download/).

3. **Install FreeRTOS**:
   - Clone FreeRTOS: `git clone https://github.com/FreeRTOS/FreeRTOS.git`
   - Alternatively, use Zephyr: `west init && west update` (see [Zephyr Docs](https://docs.zephyrproject.org/)).

4. **Install STM32CubeIDE**:
   - Download from [STMicroelectronics](https://www.st.com/en/development-tools/stm32cubeide.html).
   - Configure for your target STM32 board.

5. **Set Up OpenOCD**:
   - Linux: `sudo apt-get install openocd`
   - macOS: `brew install openocd`
   - Windows: Download from [OpenOCD](http://openocd.org/).

6. **Clone the Repository**:
   ```bash
   git clone https://github.com/karim4353/AstroGuard.git
   cd AstroGuard
   ```

7. **Build the Firmware**:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

8. **Flash to Hardware**:
   ```bash
   ./scripts/flash.sh
   ```

## Troubleshooting
- If CMake fails, ensure the ARM toolchain is in your PATH.
- Check STM32CubeIDE logs for hardware-specific issues.
- Verify OpenOCD configuration matches your board.
# Build configuration for firmware 
cmake_minimum_required(VERSION 3.20)

project(AstroGuard C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Set toolchain
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_AR arm-none-eabi-ar)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_OBJDUMP arm-none-eabi-objdump)

# Compiler flags
set(CMAKE_C_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -O2 -Wall -ffunction-sections -fdata-sections")
set(CMAKE_EXE_LINKER_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -T${CMAKE_SOURCE_DIR}/firmware/STM32F4xx.ld -Wl,--gc-sections")

# Define source files
file(GLOB_RECURSIVE SOURCES
    "${CMAKE_SOURCE_DIR}/firmware/src/*.c"
)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/firmware/include
    ${CMAKE_SOURCE_DIR}/FreeRTOS/Source/include
    ${CMAKE_SOURCE_DIR}/FreeRTOS/Source/portable/GCC/ARM_CM4F
)

# Add FreeRTOS source files
file(GLOB_RECURSIVE FREERTOS_SOURCES
    "${CMAKE_SOURCE_DIR}/FreeRTOS/Source/*.c"
    "${CMAKE_SOURCE_DIR}/FreeRTOS/Source/portable/GCC/ARM_CM4F/*.c"
    "${CMAKE_SOURCE_DIR}/FreeRTOS/Source/portable/MemMang/heap_4.c"
)

# Create executable
add_executable(${PROJECT_NAME}.elf ${SOURCES} ${FREERTOS_SOURCES})

# Generate binary and hex files
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
)
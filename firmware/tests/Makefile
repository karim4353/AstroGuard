# Makefile for building and running AstroGuard unit tests

# Compiler and tools
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# Directories
SRC_DIR = ../src
INCLUDE_DIR = ../include
TEST_DIR = .
BUILD_DIR = build

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/**/*.c)
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o) $(TEST_SRCS:$(TEST_DIR)/%.c=$(BUILD_DIR)/%.o)
TEST_EXES = $(TEST_SRCS:$(TEST_DIR)/%.c=$(BUILD_DIR)/%_test)

# Compiler flags
CFLAGS = -mcpu=cortex-m4 -mthumb -O2 -g \
         -I$(INCLUDE_DIR) -I$(TEST_DIR) \
         -DSTM32F4 -Wall -Wextra
LDFLAGS = -mcpu=cortex-m4 -mthumb -Tlinker.ld -nostartfiles

# FreeRTOS include (adjust path as needed)
FREERTOS_DIR = ../lib/FreeRTOS
CFLAGS += -I$(FREERTOS_DIR)/include -I$(FREERTOS_DIR)/portable/GCC/ARM_CM4F

# TensorFlow Lite Micro include (placeholder path)
TFLITE_DIR = ../lib/tensorflow-lite-micro
CFLAGS += -I$(TFLITE_DIR)

# Default target
all: $(TEST_EXES)

# Build test executables
$(BUILD_DIR)/%_test: $(BUILD_DIR)/%.o $(filter-out $(BUILD_DIR)/main.o,$(OBJS))
	$(CC) $(LDFLAGS) $^ -o $@

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/**/*.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Run all tests
test: $(TEST_EXES)
	@for exe in $(TEST_EXES); do \
		./$$exe && echo "$$exe passed" || echo "$$exe failed"; \
	done

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all test clean
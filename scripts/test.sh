#!/bin/bash

# Script to run all unit tests for AstroGuard

# Set test directory
TEST_DIR="firmware/tests"

# Compile tests (assuming CMake setup)
cd build
cmake ..
make

# Run all test executables
for test_file in $TEST_DIR/*.c; do
    test_name=$(basename "$test_file" .c)
    if [ -x "$test_name" ]; then
        ./$test_name
        if [ $? -ne 0 ]; then
            echo "Test $test_name failed!"
            exit 1
        fi
    fi
done

echo "All tests passed!"
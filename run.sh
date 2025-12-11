#!/bin/bash

# Check if compressor executable exists
if [ ! -f "compressor" ] && [ ! -f "compressor.exe" ]; then
    echo "Compressor executable not found. compiling..."
    g++ -std=c++17 -O3 -Wall -Wextra -o compressor main.cpp huffman.cpp
    if [ $? -ne 0 ]; then
        echo "Compilation failed."
        exit 1
    fi
    echo "Compilation successful."
fi

# Run the compressor
# If arguments are passed, forward them.
# Otherwise, it runs in interactive mode by default (handled by C++ code).

if [ -f "compressor.exe" ]; then
    ./compressor.exe "$@"
else
    ./compressor "$@"
fi

# Huffman File Compressor

A C++ command-line tool for compressing and decompressing files using Huffman coding. This project demonstrates the implementation of the Huffman algorithm for lossless data compression.

## Features

- **Compression**: Compresses text/binary files into a compact binary format.
- **Decompression**: Restores original files from the compressed binary.
- **Interactive Mode**: Easy-to-use menu for selecting files in the current directory.
- **CLI Mode**: Command-line arguments for scripts and automation.

## Build Instructions

### Prerequisites
- C++ Compiler (g++) supporting C++17
- Make (optional, for using Makefile)

### Compilation

You can compile the project using the provided `Makefile` or manually with `g++`.

**Using Make:**
```bash
make
```

**Manual Compilation:**
```bash
g++ -std=c++17 -O3 -Wall -Wextra -o compressor main.cpp huffman.cpp
```

## Usage

### Interactive Mode
Simply run the executable without arguments:
```bash
./compressor
# or on Windows
.\compressor.exe
```
Follow the on-screen prompts to select a file and choose an operation.


**Compress a file:**
```bash
./compressor compress <input_file> <output_file>
```
Example:
```bash
./compressor compress bigfile.txt compressed.bin
```

**Decompress a file:**
```bash
./compressor decompress <input_file> <output_file>
```
Example:
```bash
./compressor decompress compressed.bin original.txt
```

## Project Structure

- `main.cpp`: Entry point, handles CLI arguments and interactive mode.
- `huffman.cpp`: Implementation of Huffman coding logic (tree building, encoding, decoding).
- `huffman.hpp`: Header file defining the `Huffman` class and `Node` structure.
- `run.ps1` / `run.sh`: Helper scripts for easy running/testing.

## License

This project is open for educational use.

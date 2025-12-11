/**
 * @file main.cpp
 * @brief Entry point for the Huffman File Compressor.
 *        Handles command-line arguments and interactive mode.
 */

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include "huffman.hpp"

namespace fs = std::filesystem;

void runInteractive(Huffman& huffman) {
    std::cout << "--- File Compressor Interactive Mode ---" << std::endl;
    std::cout << "Current Directory Files:" << std::endl;

    std::vector<std::string> files;
    int index = 1;
    for (const auto& entry : fs::directory_iterator(".")) {
        if (entry.is_regular_file()) {
            std::cout << index << ". " << entry.path().filename().string() << std::endl;
            files.push_back(entry.path().filename().string());
            index++;
        }
    }

    if (files.empty()) {
        std::cout << "No files found in directory." << std::endl;
        return;
    }

    int choice;
    std::cout << "\nSelect a file number to process: ";
    if (!(std::cin >> choice) || choice < 1 || choice > static_cast<int>(files.size())) {
        std::cerr << "Invalid selection." << std::endl;
        return;
    }

    std::string inputFile = files[choice - 1];
    
    std::cout << "\nSelected File: " << inputFile << std::endl;
    std::cout << "1. Compress" << std::endl;
    std::cout << "2. Decompress" << std::endl;
    std::cout << "Enter operation (1 or 2): ";
    
    int op;
    if (!(std::cin >> op) || (op != 1 && op != 2)) {
        std::cerr << "Invalid operation." << std::endl;
        return;
    }

    std::string defaultOutput = (op == 1) ? "compressed.bin" : "decoded.txt";
    std::string outputFile;
    std::cout << "Enter output filename (default: " << defaultOutput << "): ";
    std::cin.ignore(); // clear buffer
    std::getline(std::cin, outputFile);
    
    if (outputFile.empty()) {
        outputFile = defaultOutput;
    }

    if (op == 1) {
        std::cout << "Compressing " << inputFile << " to " << outputFile << "..." << std::endl;
        huffman.compressFile(inputFile, outputFile);
    } else {
        std::cout << "Decompressing " << inputFile << " to " << outputFile << "..." << std::endl;
        huffman.decompressFile(inputFile, outputFile);
    }
}

int main(int argc, char* argv[]) {
    Huffman huffman;

    if (argc == 1) {
        runInteractive(huffman);
        std::cout << "\nPress Enter to exit...";
        std::cin.get(); 
        return 0;
    }

    if (argc != 4) {
        std::cerr << "Usage:" << std::endl;
        std::cerr << "  Interactive:" << argv[0] << std::endl;
        std::cerr << "  Compress:   " << argv[0] << " compress <input_file> <output_file>" << std::endl;
        std::cerr << "  Decompress: " << argv[0] << " decompress <input_file> <output_file>" << std::endl;
        return 1;
    }

    std::string command = argv[1];
    std::string inputFile = argv[2];
    std::string outputFile = argv[3];

    if (command == "compress") {
        std::cout << "Compressing " << inputFile << " to " << outputFile << "..." << std::endl;
        huffman.compressFile(inputFile, outputFile);
    } else if (command == "decompress") {
        std::cout << "Decompressing " << inputFile << " to " << outputFile << "..." << std::endl;
        huffman.decompressFile(inputFile, outputFile);
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
        return 1;
    }

    return 0;
}

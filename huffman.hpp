#ifndef HUFFMAN_HPP
#define HUFFMAN_HPP

/**
 * @file huffman.hpp
 * @brief Header file for Huffman compression and decompression class.
 */

#include <string>
#include <map>
#include <queue>
#include <vector>
#include <fstream>
#include <iostream>

// Huffman Tree Node
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f, Node* l = nullptr, Node* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

// Comparator for Priority Queue
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq; // Min-heap based on frequency
    }
};

class Huffman {
private:
    std::map<char, std::string> huffmanCodes;
    std::map<char, int> freqMap;
    Node* root;

    void buildTree(const std::map<char, int>& freqMap);
    void generateCodes(Node* root, std::string str);
    void deleteTree(Node* root);
    void writeHeader(std::ofstream& outFile);
    void readHeader(std::ifstream& inFile);
    
    // Helper to write bits to file
    void writeBits(std::ifstream& inFile, std::ofstream& outFile);
    // Helper to read bits from file
    void readBits(std::ifstream& inFile, std::ofstream& outFile, Node* root, long long totalChars);

public:
    Huffman();
    ~Huffman();
    void compressFile(const std::string& inputFile, const std::string& outputFile);
    void decompressFile(const std::string& inputFile, const std::string& outputFile);
};

#endif // HUFFMAN_HPP

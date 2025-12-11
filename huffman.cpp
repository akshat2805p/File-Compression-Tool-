#include "huffman.hpp"

Huffman::Huffman() : root(nullptr) {}

Huffman::~Huffman() {
    deleteTree(root);
}

void Huffman::deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void Huffman::buildTree(const std::map<char, int>& freqMap) {
    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;

    for (auto pair : freqMap) {
        pq.push(new Node(pair.first, pair.second));
    }

    // Single node case check (though file usually has more, or handle carefully)
    if (pq.empty()) return;
    
    // If only one unique character
    if (pq.size() == 1) {
        Node* single = pq.top(); pq.pop();
        // Create a dummy parent so we have a valid path (e.g. '0')
        root = new Node('\0', single->freq, single, nullptr);
        return;
    }

    while (pq.size() > 1) {
        Node* l = pq.top(); pq.pop();
        Node* r = pq.top(); pq.pop();

        Node* sum = new Node('\0', l->freq + r->freq, l, r);
        pq.push(sum);
    }

    root = pq.top();
}

void Huffman::generateCodes(Node* root, std::string str) {
    if (!root) return;

    if (!root->left && !root->right) {
        huffmanCodes[root->ch] = str;
        return;
    }

    generateCodes(root->left, str + "0");
    generateCodes(root->right, str + "1");
}

void Huffman::writeHeader(std::ofstream& outFile) {
    // Write size of map
    int size = freqMap.size();
    outFile.write(reinterpret_cast<char*>(&size), sizeof(size));

    // Write map contents
    for (auto pair : freqMap) {
        char ch = pair.first;
        int freq = pair.second;
        outFile.write(&ch, sizeof(ch));
        outFile.write(reinterpret_cast<char*>(&freq), sizeof(freq));
    }
}

void Huffman::readHeader(std::ifstream& inFile) {
    freqMap.clear();
    int size = 0;
    inFile.read(reinterpret_cast<char*>(&size), sizeof(size));

    for (int i = 0; i < size; ++i) {
        char ch;
        int freq;
        inFile.read(&ch, sizeof(ch));
        inFile.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        freqMap[ch] = freq;
    }
}

void Huffman::writeBits(std::ifstream& inFile, std::ofstream& outFile) {
    // Reset file pointer to beginning to read data again
    inFile.clear();
    inFile.seekg(0, std::ios::beg);

    char ch;
    unsigned char buffer = 0;
    int bitCount = 0;

    // Use noskipws to read whitespace characters too
    while (inFile.get(ch)) {
        std::string code = huffmanCodes[ch];
        for (char bit : code) {
            if (bit == '1') {
                buffer |= (1 << (7 - bitCount));
            }
            bitCount++;
            if (bitCount == 8) {
                outFile.write(reinterpret_cast<char*>(&buffer), sizeof(buffer));
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    // Write remaining bits (padding)
    if (bitCount > 0) {
        outFile.write(reinterpret_cast<char*>(&buffer), sizeof(buffer));
    }
}

void Huffman::readBits(std::ifstream& inFile, std::ofstream& outFile, Node* root, long long totalChars) {
    Node* curr = root;
    unsigned char buffer;
    long long charsDecoded = 0;

    while (inFile.read(reinterpret_cast<char*>(&buffer), sizeof(buffer))) {
        for (int i = 0; i < 8; ++i) {
            if (charsDecoded >= totalChars) break;

            int bit = (buffer >> (7 - i)) & 1;
            if (bit == 0) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }

            if (!curr->left && !curr->right) {
                outFile.put(curr->ch);
                charsDecoded++;
                curr = root;
            }
        }
        if (charsDecoded >= totalChars) break;
    }
}

void Huffman::compressFile(const std::string& inputFile, const std::string& outputFile) {
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Error opening input file: " << inputFile << std::endl;
        return;
    }

    // Step 1: Count frequencies
    freqMap.clear();
    char ch;
    while (inFile.get(ch)) {
        freqMap[ch]++;
    }

    // If file is empty
    if (freqMap.empty()) {
        std::ofstream outFile(outputFile, std::ios::binary); 
        // Just write explicit 0 size header
        int size = 0;
        outFile.write(reinterpret_cast<char*>(&size), sizeof(size));
        return;
    }

    // Step 2: Build Tree and Codes
    buildTree(freqMap);
    huffmanCodes.clear();
    generateCodes(root, "");

    // Step 3: Write Output
    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "Error opening output file: " << outputFile << std::endl;
        return;
    }

    writeHeader(outFile);
    writeBits(inFile, outFile);

    inFile.close();
    outFile.close();

    std::cout << "Compression successful." << std::endl;
}

void Huffman::decompressFile(const std::string& inputFile, const std::string& outputFile) {
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Error opening input file: " << inputFile << std::endl;
        return;
    }

    readHeader(inFile);

    if (freqMap.empty()) {
        // Empty file case
        std::ofstream outFile(outputFile, std::ios::binary);
        return;
    }

    buildTree(freqMap);

    long long totalChars = 0;
    for (auto pair : freqMap) {
        totalChars += pair.second;
    }

    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "Error opening output file: " << outputFile << std::endl;
        return;
    }

    readBits(inFile, outFile, root, totalChars);

    inFile.close();
    outFile.close();

    std::cout << "Decompression successful." << std::endl;
}

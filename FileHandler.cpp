#include "FileHandler.h"
#include <fstream>
#include <sstream>

FileHandler::FileHandler(std::string fname) : filename(fname) {}

void FileHandler::loadRecords(AVLTree& tree, Trie& trie) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) return;

    std::string line;
    while (std::getline(inFile, line)) {
        std::istringstream iss(line);
        std::string domain, ip, type;
        if (iss >> domain >> ip >> type) {
            tree.insertRecord({domain, ip, type});
            trie.insert(domain);
        }
    }
    inFile.close();
}

void FileHandler::saveInorder(AVLNode* node, std::ofstream& outFile) {
    if (node != nullptr) {
        saveInorder(node->left, outFile);
        outFile << node->record.domain << " " << node->record.ip << " " << node->record.type << "\n";
        saveInorder(node->right, outFile);
    }
}

void FileHandler::saveRecords(AVLTree& tree) {
    std::ofstream outFile(filename, std::ofstream::trunc);
    if (outFile.is_open()) {
        saveInorder(tree.getRoot(), outFile);
        outFile.close();
    }
}

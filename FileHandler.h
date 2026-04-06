#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "AVLTree.h"
#include "Trie.h"
#include <string>

class FileHandler {
private:
    std::string filename;
    void saveInorder(AVLNode* node, std::ofstream& outFile);

public:
    FileHandler(std::string fname);
    void loadRecords(AVLTree& tree, Trie& trie);
    void saveRecords(AVLTree& tree);
};

#endif

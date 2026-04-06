#ifndef AVLTREE_H
#define AVLTREE_H

#include <string>
#include <iostream>
#include "DNSRecord.h"

struct AVLNode {
    DNSRecord record;
    int height;
    AVLNode* left;
    AVLNode* right;

    AVLNode(DNSRecord rec) : record(rec), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* N);
    int getBalance(AVLNode* N);
    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);

    AVLNode* insert(AVLNode* node, DNSRecord record);
    AVLNode* minValueNode(AVLNode* node);
    AVLNode* remove(AVLNode* root, std::string domain);
    AVLNode* search(AVLNode* root, std::string domain);
    void inorder(AVLNode* root);

    void destroyTree(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    void insertRecord(DNSRecord record);
    void deleteRecord(std::string domain);
    DNSRecord* searchRecord(std::string domain);
    void displayRecords();
    AVLNode* getRoot() const { return root; }
};

#endif

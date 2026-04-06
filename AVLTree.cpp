#include "AVLTree.h"
#include <algorithm>

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() {
    destroyTree(root);
}

void AVLTree::destroyTree(AVLNode* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

int AVLTree::getHeight(AVLNode* N) {
    if (N == nullptr) return 0;
    return N->height;
}

int AVLTree::getBalance(AVLNode* N) {
    if (N == nullptr) return 0;
    return getHeight(N->left) - getHeight(N->right);
}

AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* AVLTree::insert(AVLNode* node, DNSRecord record) {
    if (node == nullptr) return new AVLNode(record);

    if (record.domain < node->record.domain)
        node->left = insert(node->left, record);
    else if (record.domain > node->record.domain)
        node->right = insert(node->right, record);
    else {
        node->record = record; // update if exists
        return node;
    }

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    if (balance > 1 && record.domain < node->left->record.domain)
        return rightRotate(node);

    if (balance < -1 && record.domain > node->right->record.domain)
        return leftRotate(node);

    if (balance > 1 && record.domain > node->left->record.domain) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && record.domain < node->right->record.domain) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

AVLNode* AVLTree::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

AVLNode* AVLTree::remove(AVLNode* root, std::string domain) {
    if (root == nullptr) return root;

    if (domain < root->record.domain)
        root->left = remove(root->left, domain);
    else if (domain > root->record.domain)
        root->right = remove(root->right, domain);
    else {
        if ((root->left == nullptr) || (root->right == nullptr)) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else
                *root = *temp;
            delete temp;
        } else {
            AVLNode* temp = minValueNode(root->right);
            root->record = temp->record;
            root->right = remove(root->right, temp->record.domain);
        }
    }

    if (root == nullptr) return root;

    root->height = 1 + std::max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

AVLNode* AVLTree::search(AVLNode* root, std::string domain) {
    if (root == nullptr || root->record.domain == domain)
        return root;

    if (root->record.domain < domain)
        return search(root->right, domain);

    return search(root->left, domain);
}

void AVLTree::inorder(AVLNode* root) {
    if (root != nullptr) {
        inorder(root->left);
        std::cout << root->record.domain << " \t " << root->record.ip << " \t " << root->record.type << std::endl;
        inorder(root->right);
    }
}

void AVLTree::insertRecord(DNSRecord record) {
    root = insert(root, record);
}

void AVLTree::deleteRecord(std::string domain) {
    root = remove(root, domain);
}

DNSRecord* AVLTree::searchRecord(std::string domain) {
    AVLNode* res = search(root, domain);
    if (res != nullptr) return &(res->record);
    return nullptr;
}

void AVLTree::displayRecords() {
    inorder(root);
}

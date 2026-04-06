#include "LRUCache.h"

LRUCacheList::LRUCacheList() {
    head = new LRUNode("", "");
    tail = new LRUNode("", "");
    head->next = tail;
    tail->prev = head;
}

LRUCacheList::~LRUCacheList() {
    LRUNode* curr = head;
    while (curr != nullptr) {
        LRUNode* next = curr->next;
        delete curr;
        curr = next;
    }
}

void LRUCacheList::addFront(LRUNode* node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

void LRUCacheList::removeNode(LRUNode* node) {
    LRUNode* prevNode = node->prev;
    LRUNode* nextNode = node->next;
    prevNode->next = nextNode;
    nextNode->prev = prevNode;
}

void LRUCacheList::moveToFront(LRUNode* node) {
    removeNode(node);
    addFront(node);
}

LRUNode* LRUCacheList::removeTail() {
    LRUNode* res = tail->prev;
    removeNode(res);
    return res;
}

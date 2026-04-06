#ifndef LRUCACHE_H
#define LRUCACHE_H

#include <string>
#include "DNSRecord.h"

struct LRUNode {
    std::string domain;
    std::string ip;
    LRUNode* prev;
    LRUNode* next;
    
    LRUNode(std::string d, std::string i) : domain(d), ip(i), prev(nullptr), next(nullptr) {}
};

class LRUCacheList {
private:
    LRUNode* head;
    LRUNode* tail;

public:
    LRUCacheList();
    ~LRUCacheList();

    void addFront(LRUNode* node);
    void removeNode(LRUNode* node);
    void moveToFront(LRUNode* node);
    LRUNode* removeTail();
};

#endif

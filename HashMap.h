#ifndef HASHMAP_H
#define HASHMAP_H

#include <unordered_map>
#include <string>
#include "LRUCache.h"

class HashMapCache {
private:
    int capacity;
    std::unordered_map<std::string, LRUNode*> map;
    LRUCacheList lruList;

public:
    HashMapCache(int cap = 10);
    ~HashMapCache();

    std::string get(std::string domain);
    void put(std::string domain, std::string ip);
    void remove(std::string domain);
};

#endif

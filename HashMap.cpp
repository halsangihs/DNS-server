#include "HashMap.h"

HashMapCache::HashMapCache(int cap) : capacity(cap) {}

HashMapCache::~HashMapCache() {
    for (auto& pair : map) {
        delete pair.second;
    }
}

std::string HashMapCache::get(std::string domain) {
    if (map.find(domain) != map.end()) {
        LRUNode* node = map[domain];
        lruList.moveToFront(node);
        return node->ip;
    }
    return "";
}

void HashMapCache::put(std::string domain, std::string ip) {
    if (map.find(domain) != map.end()) {
        LRUNode* node = map[domain];
        node->ip = ip;
        lruList.moveToFront(node);
    } else {
        LRUNode* newNode = new LRUNode(domain, ip);
        map[domain] = newNode;
        lruList.addFront(newNode);
        
        if (map.size() > capacity) {
            LRUNode* tailNode = lruList.removeTail();
            map.erase(tailNode->domain);
            delete tailNode;
        }
    }
}

void HashMapCache::remove(std::string domain) {
    if (map.find(domain) != map.end()) {
        LRUNode* node = map[domain];
        lruList.removeNode(node);
        map.erase(domain);
        delete node;
    }
}

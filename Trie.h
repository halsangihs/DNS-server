#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <unordered_map>
#include <vector>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord;
    TrieNode() : isEndOfWord(false) {}
    ~TrieNode() {
        for (auto& pair : children) {
            delete pair.second;
        }
    }
};

class Trie {
private:
    TrieNode* root;
    void findAllWords(TrieNode* node, std::string currentPrefix, std::vector<std::string>& results);
    bool removeHelper(TrieNode* node, const std::string& word, int depth);

public:
    Trie();
    ~Trie();
    
    void insert(std::string domain);
    void remove(std::string domain);
    std::vector<std::string> getSuggestions(std::string prefix);
};

#endif

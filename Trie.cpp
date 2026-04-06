#include "Trie.h"

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    delete root;
}

void Trie::insert(std::string domain) {
    TrieNode* current = root;
    for (char c : domain) {
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = new TrieNode();
        }
        current = current->children[c];
    }
    current->isEndOfWord = true;
}

bool Trie::removeHelper(TrieNode* node, const std::string& word, int depth) {
    if (!node) return false;

    if (depth == word.length()) {
        if (!node->isEndOfWord) return false;
        node->isEndOfWord = false;
        return node->children.empty();
    }

    char c = word[depth];
    if (node->children.find(c) == node->children.end()) {
        return false;
    }

    bool shouldDeleteCurrentNode = removeHelper(node->children[c], word, depth + 1);

    if (shouldDeleteCurrentNode) {
        delete node->children[c];
        node->children.erase(c);
        return !node->isEndOfWord && node->children.empty();
    }
    
    return false;
}

void Trie::remove(std::string domain) {
    removeHelper(root, domain, 0);
}

void Trie::findAllWords(TrieNode* node, std::string currentPrefix, std::vector<std::string>& results) {
    if (node->isEndOfWord) {
        results.push_back(currentPrefix);
    }
    for (auto const& pair : node->children) {
        findAllWords(pair.second, currentPrefix + pair.first, results);
    }
}

std::vector<std::string> Trie::getSuggestions(std::string prefix) {
    std::vector<std::string> results;
    TrieNode* current = root;
    
    for (char c : prefix) {
        if (current->children.find(c) == current->children.end()) {
            return results;
        }
        current = current->children[c];
    }
    
    findAllWords(current, prefix, results);
    return results;
}

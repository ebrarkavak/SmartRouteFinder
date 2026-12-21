#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <unordered_map>
#include <vector>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord = false;
    std::string fullWord = "";
};

class Trie {
private:
    TrieNode* root;
    void collectWords(TrieNode* node, std::vector<std::string>& results) const;
    void destroy(TrieNode* node);

public:
    Trie();
    ~Trie();

    void insert(const std::string& word);
    bool search(const std::string& word) const;
    std::vector<std::string> autocomplete(const std::string& prefix) const;
};

#endif
#include "Trie.h"
#include <cctype>

static std::string toLowerStr(const std::string& s) {
    std::string res = s;
    for (char& c : res) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return res;
}

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    destroy(root);
}

void Trie::destroy(TrieNode* node) {
    if (!node) return;
    for (auto& pair : node->children) {
        destroy(pair.second);
    }
    delete node;
}

void Trie::insert(const std::string& word) {
    TrieNode* curr = root;
    std::string lower = toLowerStr(word);

    for (char c : lower) {
        if (curr->children.find(c) == curr->children.end()) {
            curr->children[c] = new TrieNode();
        }
        curr = curr->children[c];
    }
    curr->isEndOfWord = true;
    curr->fullWord = word;
}

bool Trie::search(const std::string& word) const {
    TrieNode* curr = root;
    std::string lower = toLowerStr(word);

    for (char c : lower) {
        auto it = curr->children.find(c);
        if (it == curr->children.end()) return false;
        curr = it->second;
    }
    return curr->isEndOfWord;
}

void Trie::collectWords(TrieNode* node, std::vector<std::string>& results) const {
    if (!node) return;
    if (node->isEndOfWord) {
        results.push_back(node->fullWord);
    }
    for (const auto& pair : node->children) {
        collectWords(pair.second, results);
    }
}

std::vector<std::string> Trie::autocomplete(const std::string& prefix) const {
    std::vector<std::string> results;
    TrieNode* curr = root;
    std::string lower = toLowerStr(prefix);

    for (char c : lower) {
        auto it = curr->children.find(c);
        if (it == curr->children.end()) return results;
        curr = it->second;
    }

    collectWords(curr, results);
    return results;
}
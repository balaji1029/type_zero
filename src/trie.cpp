#include "trie.h"
#include <iostream>

Trie::Trie(const std::string& chars) : num_of_chars(chars.size()) {
    if (num_of_chars <= 0) {
        throw std::invalid_argument("Number of characters must be greater than 0");
    }
    root = std::make_unique<TrieNode>();
    root->children.resize(num_of_chars);
    for (int i = 0; i < num_of_chars; ++i) {
        char_to_index[chars[i]] = i; // Map each character to its index
    }
    root->is_end_of_word = false;
}

Trie::~Trie() = default;

void Trie::insert(const std::string& word) {
    TrieNode* current = root.get();
    for (char c : word) {
        // std::cout << "Inserting character: " << c << std::endl;
        if (char_to_index.find(c) == char_to_index.end()) {
            throw std::out_of_range("Character not in the defined character set");
        }
        int index = char_to_index[c];
        if (index < 0 || index >= num_of_chars) {
            throw std::out_of_range("Character not in the defined character set");
        }
        if (!current->children[index]) {
            current->children[index] = std::make_unique<TrieNode>();
            current->children[index]->children.resize(num_of_chars);
        }
        current = current->children[index].get();
    }
    current->is_end_of_word = true;
}

bool Trie::search(const std::string& word) const {
    TrieNode* current = root.get();
    for (char c : word) {
        if (char_to_index.find(c) == char_to_index.end()) {
            throw std::out_of_range("Character not in the defined character set");
        }
        int index = char_to_index.at(c);
        if (index < 0 || index >= num_of_chars || !current->children[index]) {
            return false; // Character not found or path does not exist
        }
        current = current->children[index].get();
    }
    return current->is_end_of_word;
}
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

struct TrieNode {
    std::vector<std::unique_ptr<TrieNode>> children;
    bool is_end_of_word;
};

class Trie{
    int num_of_chars;
    std::unordered_map<char, int> char_to_index; // Maps characters to their index in the children vector
    std::unique_ptr<TrieNode> root;
    
public:
    Trie(const std::string& chars);
    ~Trie();

    void insert(const std::string& word);
    bool search(const std::string& word) const;
};
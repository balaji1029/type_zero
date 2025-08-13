#include <trie.h>
#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <iostream>

int main() {
    Trie trie("abc"); // Initialize Trie with characters 'a', 'b', 'c'

    trie.insert("a");
    trie.insert("ab");
    trie.insert("abc");
    trie.insert("b");
    trie.insert("c");
    trie.insert("ba");

    // Test search functionality
    std::vector<std::string> test_words = {"a", "ab", "abc", "b", "c", "ba", "d", "ac"};
    for (const auto& word : test_words) {
        try {
            bool found = trie.search(word);
            std::cout << "Searching for '" << word << "': " << (found ? "Found" : "Not Found") << std::endl;
            // trie.insert(word);
        } catch (const std::out_of_range& e) {
            std::cout << "Caught expected exception for inserting '" << word << "': " << e.what() << std::endl;
        }
    }
    
    // Test invalid character handling
    try {
        trie.insert("d"); // This should throw an exception since 'd' is not in the character set
    } catch (const std::out_of_range& e) {
        std::cout << "Caught expected exception: " << e.what() << std::endl;
    }
    // Test searching for a word with an invalid character
    try {
        bool found = trie.search("d");
        std::cout << "Searching for 'd': " << (found ? "Found" : "Not Found") << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "Caught expected exception: " << e.what() << std::endl;
    }
    return 0;
}

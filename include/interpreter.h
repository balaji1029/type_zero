#pragma once
#include <string>
#include <unordered_map>
#include "trie.h"

struct Rule {
    std::string lhs; // Left-hand side of the rule
    std::string rhs; // Right-hand side of the rule
    int max_iterations; // Maximum number of iterations for this rule
    Rule() : lhs(""), rhs(""), max_iterations(0) {}
    Rule(const std::string& lhs, const std::string& rhs, int max_iterations)
        : lhs(lhs), rhs(rhs), max_iterations(max_iterations) {}
};

class Interpreter {
    std::string chars;
    std::unordered_map<std::string, Rule> rules;
    Trie trie; // Trie to store the rules for efficient searching

    public:
    Interpreter(const std::string& chars);
    ~Interpreter() = default;

    void add_rule(const std::string& lhs, const std::string& rhs, int max_iterations);
    std::string build(std::string& input);
};
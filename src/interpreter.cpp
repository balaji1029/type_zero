#include "interpreter.h"
#include <iostream>

Interpreter::Interpreter(const std::string& chars) : chars(chars), trie(chars) {
    if (chars.empty()) {
        throw std::invalid_argument("Character set cannot be empty");
    }
    trie = Trie(chars); 
}

void Interpreter::add_rule(const std::string& lhs, const std::string& rhs, int max_iterations) {
    if (lhs.empty()) {
        throw std::invalid_argument("LHS of the rule cannot be empty");
    }
    // if (max_iterations <= 0) {
    //     throw std::invalid_argument("Max iterations must be greater than 0");
    // }
    rules[lhs] = Rule(lhs, rhs, max_iterations);
}

std::string Interpreter::build(std::string& input) {
    std::string result = input;
    // Apply rules until no more rules can be applied
    bool changed = true;

    while (changed) {
        changed = false;
        for (auto& [lhs, rule] : rules) {
            if (rule.max_iterations == 0) continue; // Skip if max iterations is 0
            size_t pos = result.find(lhs);
            if (pos != std::string::npos) {
                result.replace(pos, lhs.length(), rule.rhs);
                // rule.max_iterations--; // Decrease the max iterations for this rule
                if (rule.max_iterations > 0) {
                    rule.max_iterations--; // Decrease the max iterations for this rule
                }
                changed = true;
                // std::cout << "Rule not applied: " << lhs << " -> " << rule.rhs << std::endl;
                std::cout << "Applied rule: " << lhs << " -> " << rule.rhs << ", Result: " << result << std::endl;
                break; // Restart from the beginning after a replacement
            }
        }
    }

    return result;
}
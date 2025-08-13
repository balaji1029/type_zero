#include "interpreter.h"
#include <iostream>


int main(int argc, char* argv[]) {
    
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <number>" << std::endl;
        return 1;
    }

    int num = argv[1] ? std::atoi(argv[1]) : 0;
    
    try {
        Interpreter interpreter("SaABCEX#"); // Initialize Interpreter with characters 'a', 'b', 'c'
        
        // Add rules
        // interpreter.add_rule("S", "aABX#", 1);
        // interpreter.add_rule("ABX", "AaXBX", -1);
        // interpreter.add_rule("XBX", "aaXXB", -1);
        // interpreter.add_rule("Xaa", "aaX", -1);
        // interpreter.add_rule("Aa", "aA", -1);
        // interpreter.add_rule("B#", "C#", num);
        // // interpreter.add_rule("B#", "E", -1);
        // interpreter.add_rule("XC", "CX", -1);
        // interpreter.add_rule("XE", "E", -1);
        // interpreter.add_rule("AC", "AB", -1);
        // interpreter.add_rule("aAE", "a", -1);
        
        std::string input = "S";
        // interpreter.add_rule("B#", "E", 1); // Add a rule to replace 'a' with 'b'
        // std::string result2 = interpreter.build(result);
        
        interpreter.add_rule("L", "ALB", num);
        interpreter.add_rule("S", "sL#", -1);
        interpreter.add_rule("AdB", "aBd", -1);
        interpreter.add_rule("Bd#", "d#", -1);
        interpreter.add_rule("AB", "aaBA", -1);
        interpreter.add_rule("sd#", "", -1);
        interpreter.add_rule("Ba", "aB", -1);
        interpreter.add_rule("Aa", "aA", -1);
        interpreter.add_rule("sa", "as", -1);
        std::string result = interpreter.build(input);
        interpreter.add_rule("L", "d", 1);
        std::string result2 = interpreter.build(result);
        
        std::cout << "Result after applying rules: " << result2 << std::endl; // Expected: "ab"
        std::cout << "Size of result: " << result2.size() << std::endl; // Expected: 2
        std::cout << num << std::endl; // Print the number passed as an argument
        // Test invalid rule addition
        // try {
        //     interpreter.add_rule("", "d", 1); // This should throw an exception
        // } catch (const std::invalid_argument& e) {
        //     std::cout << "Caught expected exception: " << e.what() << std::endl;
        // }
        
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
    }
    
    return 0;
}
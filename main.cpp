#include <iostream>
#include "src/Shunting-Yard-Algorithm.h"

int main() {
    Calculator<std::string> s;

    // Prints out the number 7
    std::cout << s.evaluate("2 + 5") << std::endl;

    // Prints out the number 33
    std::cout << s.evaluate("3 + 6 * 5") << std::endl;

    // Prints out the number 20
    std::cout << s.evaluate("4 * (2 + 3)") << std::endl;

    // Prints out the number 2
    std::cout << s.evaluate("(7 + 9) / 8") << std::endl;

    // Prints out the number 55
    std::cout << s.evaluate("(7 * 9) - 8") << std::endl;

    // Prints out the number 4
    std::cout << s.evaluate("9 - 5") << std::endl;
}

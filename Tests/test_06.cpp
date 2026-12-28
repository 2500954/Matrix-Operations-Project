// Practice test 06 - Inverse and division. Build this as a separate console application.
#include "../src/Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Test 06 - Inverse and division\n"
              << "Input    inverse of [1 -2.5;4 5.2], then [2] / [1+i]\n";
    try {
        const Matrix a = parseMatrix("[1 -2.5;4 5.2]");
        const std::string actual = formatMatrix(inverse(a)) + " "
            + formatMatrix(divide(parseMatrix("[2]"), parseMatrix("[1+i]")));
        const std::string expected = "[0.3421 0.1645;-0.2632 0.0658] [1-1i]";
        std::cout << "Expected " << expected << "\nActual   " << actual << '\n';
        bool rejected = false;
        try {
            inverse(parseMatrix("[1 2;2 4]"));
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        std::cout << "Reject singular matrix ... " << (rejected ? "yes" : "no") << '\n';
        if (actual == expected && rejected) {
            std::cout << "PASS\n";
            return 0;
        }
    } catch (const std::exception& error) {
        std::cout << "Unexpected exception: " << error.what() << '\n';
    }
    std::cout << "FAIL\n";
    return 1;
}

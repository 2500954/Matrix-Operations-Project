// Practice test 05 - Determinant. Build this as a separate console application.
#include "../src/Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Test 05 - Determinant\n"
              << "Input    [1 -2.5;4 5.2], [0 2;3 4] and [1 2;2 4]\n";
    try {
        const std::string actual = formatValue(determinant(parseMatrix("[1 -2.5;4 5.2]"))) + " "
            + formatValue(determinant(parseMatrix("[0 2;3 4]"))) + " "
            + formatValue(determinant(parseMatrix("[1 2;2 4]")));
        const std::string expected = "15.2 -6 0";
        std::cout << "Expected " << expected << "\nActual   " << actual << '\n';
        bool rejected = false;
        try {
            determinant(parseMatrix("[1;2]"));
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        std::cout << "Reject nonsquare determinant ... " << (rejected ? "yes" : "no") << '\n';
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

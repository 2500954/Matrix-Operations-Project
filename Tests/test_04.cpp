// Practice test 04 - Matrix product and power. Build this as a separate console application.
#include "../src/Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Test 04 - Matrix product and power\n"
              << "Input    A = [1 -2.5;4 5.2], A*A and A^2\n";
    try {
        const Matrix a = parseMatrix("[1 -2.5;4 5.2]");
        const std::string actual = formatMatrix(multiply(a, a)) + " " + formatMatrix(power(a, 2));
        const std::string expected = "[-9 -15.5;24.8 17.04] [-9 -15.5;24.8 17.04]";
        std::cout << "Expected " << expected << "\nActual   " << actual << '\n';
        bool rejected = false;
        try {
            power(parseMatrix("[1 2]"), 2);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        std::cout << "Reject nonsquare power ... " << (rejected ? "yes" : "no") << '\n';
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

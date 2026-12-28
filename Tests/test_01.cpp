// Practice test 01 - Matrix input. Build this as a separate console application.
#include "../src/Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Test 01 - Matrix input\n"
              << "Input    [1 -2.5;4 5.2]\n";
    try {
        const Matrix a = parseMatrix("[1 -2.5;4 5.2]");
        const std::string actual = std::to_string(a.rows()) + "x" + std::to_string(a.cols())
            + " last=" + formatValue(a(1, 1));
        const std::string expected = "2x2 last=5.2";
        std::cout << "Expected " << expected << "\nActual   " << actual << '\n';
        bool rejected = false;
        try {
            parseMatrix("[1 2;3]");
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        std::cout << "Reject uneven row lengths ... " << (rejected ? "yes" : "no") << '\n';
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

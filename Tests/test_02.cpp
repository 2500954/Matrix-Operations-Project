// Practice test 02 - Complex numbers. Build this as a separate console application.
#include "../src/Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Test 02 - Complex numbers\n"
              << "Input    3-j2 and -i\n";
    try {
        const std::string actual = formatValue(parseValue("3-j2")) + " " + formatValue(parseValue("-i"));
        const std::string expected = "3-2i -1i";
        std::cout << "Expected " << expected << "\nActual   " << actual << '\n';
        bool rejected = false;
        try {
            parseValue("3+ii");
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        std::cout << "Reject duplicate unit ... " << (rejected ? "yes" : "no") << '\n';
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

// Practice test 03 - Addition, subtraction and transpose. Build this as a separate console application.
#include "../src/Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Test 03 - Addition, subtraction and transpose\n"
              << "Input    A = [1 -2.5;4 5.2], B = [1 1;1 1]\n";
    try {
        const Matrix a = parseMatrix("[1 -2.5;4 5.2]");
        const Matrix b = parseMatrix("[1 1;1 1]");
        const std::string actual = formatMatrix(add(a, b)) + " " + formatMatrix(subtract(a, b))
            + " " + formatMatrix(transpose(a));
        const std::string expected = "[2 -1.5;5 6.2] [0 -3.5;3 4.2] [1 4;-2.5 5.2]";
        std::cout << "Expected " << expected << "\nActual   " << actual << '\n';
        bool rejected = false;
        try {
            add(parseMatrix("[1]"), parseMatrix("[2 3]"));
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        std::cout << "Reject different sizes ... " << (rejected ? "yes" : "no") << '\n';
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

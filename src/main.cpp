#include "Matrix.h"
#include <iostream>
#include <stdexcept>

int main() {
    try {
        const Matrix a = parseMatrix(readLine());
        const std::string op = readLine();
        if (op.size() != 1) throw std::invalid_argument("Operator");

        // Format the entire answer first so an error never prints half a matrix.
        std::string answer;
        switch (op[0]) {
            case '+': answer = formatMatrix(add(a, parseMatrix(readLine()))); break;
            case '-': answer = formatMatrix(subtract(a, parseMatrix(readLine()))); break;
            case '*': answer = formatMatrix(multiply(a, parseMatrix(readLine()))); break;
            case '/': answer = formatMatrix(divide(a, parseMatrix(readLine()))); break;
            case '^': answer = formatMatrix(power(a, parsePower(readLine()))); break;
            case 'T': answer = formatMatrix(transpose(a)); break;
            case 'D': answer = formatValue(determinant(a)); break;
            case 'I': answer = formatMatrix(inverse(a)); break;
            default: throw std::invalid_argument("Unknown operator");
        }
        std::cout << answer;
    } catch (const std::exception&) {
        std::cout << "ERROR";
    }
    return 0;
}

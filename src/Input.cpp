#include "Matrix.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

Matrix::Matrix(int rows, int cols) : height(rows), width(cols) {
    if (rows < 1 || cols < 1 || rows > MAX_SIZE || cols > MAX_SIZE)
        throw std::invalid_argument("Size outside 1..100");
    data.resize(rows * cols); // Entries start at zero.
}

void Matrix::swapRows(int a, int b) {
    for (int c = 0; c < width; ++c)
        std::swap((*this)(a, c), (*this)(b, c));
}

Matrix Matrix::identity(int size) {
    Matrix result(size, size);
    for (int i = 0; i < size; ++i)
        result(i, i) = 1.0f;
    return result;
}

std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line))
        throw std::invalid_argument("Missing line");
    if (!line.empty() && line.back() == '\r')
        line.pop_back(); // Also accept Windows text files on other systems.
    return line;
}

Matrix parseMatrix(const std::string& text) {
    if (text.size() < 3 || text.front() != '[' || text.back() != ']')
        throw std::invalid_argument("Brackets");

    // Count rows and the width of the first row before allocating anything.
    int rows = 1, cols = 1;
    for (char ch : text) {
        if (ch == ';') ++rows;
        if (ch == ' ' && rows == 1) ++cols;
        if (rows > MAX_SIZE || cols > MAX_SIZE)
            throw std::invalid_argument("Matrix too large");
    }
    Matrix a(rows, cols);
    std::size_t start = 1;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const std::size_t end = text.find_first_of(" ;]", start);
            char separator = ' ';
            if (c == cols - 1) separator = (r == rows - 1) ? ']' : ';';
            if (end == std::string::npos || start == end || text[end] != separator)
                throw std::invalid_argument("Missing entry or uneven row");
            a(r, c) = parseValue(text.substr(start, end - start));
            start = end + 1;
        }
    }
    if (start != text.size())
        throw std::invalid_argument("Extra input");
    return a;
}

Exponent parsePower(const std::string& text) {
    const std::size_t start = (!text.empty() && text[0] == '+') ? 1 : 0;
    if (start == text.size() || text.find_first_not_of("0123456789", start) != std::string::npos)
        throw std::invalid_argument("Expected a positive integer");
    const Exponent x = std::stoull(text);
    if (x == 0) throw std::invalid_argument("Zero power");
    return x;
}

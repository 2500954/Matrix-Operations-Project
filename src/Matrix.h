#pragma once
#include <complex>
#include <string>
#include <vector>

// The real and imaginary components of every entry are both float.
using Value = std::complex<float>;
using Exponent = unsigned long long;
constexpr int MAX_SIZE = 100;

class Matrix {
    int height, width;
    std::vector<Value> data;
public:
    Matrix(int rows, int cols);
    int rows() const { return height; }
    int cols() const { return width; }
    bool square() const { return height == width; }
    Value& operator()(int r, int c) { return data.at(r * width + c); }
    Value operator()(int r, int c) const { return data.at(r * width + c); }
    void swapRows(int a, int b);
    static Matrix identity(int size);
};

// 01 - Matrix storage and input
std::string readLine();
Matrix parseMatrix(const std::string& text);
Exponent parsePower(const std::string& text);

// 02 - Real and complex numbers, output
Value parseValue(const std::string& token);
std::string formatValue(Value x);
std::string formatMatrix(const Matrix& a);

// 03 - Basic operations and main program
Matrix add(const Matrix& a, const Matrix& b);
Matrix subtract(const Matrix& a, const Matrix& b);
Matrix transpose(const Matrix& a);

// 04 - Products and positive integer powers
Matrix multiply(const Matrix& a, const Matrix& b);
Matrix power(Matrix base, Exponent x);

// 05 - Pivot selection and determinant
std::vector<float> rowScales(const Matrix& a);
int pivotRow(const Matrix& a, const std::vector<float>& scales, int col);
Value reducedEntry(Value oldValue, Value correction);
Value determinant(Matrix a);

// 06 - Inverse and right division
Matrix inverse(Matrix a);
Matrix divide(const Matrix& a, const Matrix& b);

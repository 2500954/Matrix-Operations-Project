#include "Matrix.h"
#include <stdexcept>

static void requireSameSize(const Matrix& a, const Matrix& b) {
    if (a.rows() != b.rows() || a.cols() != b.cols())
        throw std::invalid_argument("Different sizes");
}

Matrix add(const Matrix& a, const Matrix& b) {
    requireSameSize(a, b);
    Matrix result(a.rows(), a.cols());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c)
            result(r, c) = a(r, c) + b(r, c);
    return result;
}

Matrix subtract(const Matrix& a, const Matrix& b) {
    requireSameSize(a, b);
    Matrix result(a.rows(), a.cols());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c)
            result(r, c) = a(r, c) - b(r, c);
    return result;
}

Matrix transpose(const Matrix& a) {
    Matrix result(a.cols(), a.rows());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c)
            result(c, r) = a(r, c); // Ordinary transpose, without conjugation.
    return result;
}

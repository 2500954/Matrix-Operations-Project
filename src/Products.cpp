#include "Matrix.h"
#include <stdexcept>

Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a.cols() != b.rows())
        throw std::invalid_argument("Incompatible product");
    Matrix result(a.rows(), b.cols());
    for (int r = 0; r < a.rows(); ++r) {
        for (int c = 0; c < b.cols(); ++c) {
            Value sum = 0.0f;
            for (int k = 0; k < a.cols(); ++k)
                sum += a(r, k) * b(k, c);
            result(r, c) = sum;
        }
    }
    return result;
}

Matrix power(Matrix base, Exponent x) {
    if (!base.square() || x == 0)
        throw std::invalid_argument("Invalid power");
    Matrix result = Matrix::identity(base.rows());
    // Repeated squaring needs only O(log x) matrix multiplications.
    while (x > 0) {
        if (x % 2 == 1) result = multiply(result, base);
        x /= 2;
        if (x > 0) base = multiply(base, base);
    }
    return result;
}

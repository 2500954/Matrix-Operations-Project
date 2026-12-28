#include "Matrix.h"
#include <stdexcept>
#include <utility>

Matrix inverse(Matrix a) {
    if (!a.square()) throw std::invalid_argument("Non-square inverse");
    const int n = a.rows();
    const Matrix original = a;
    Matrix right = Matrix::identity(n);
    std::vector<float> scales = rowScales(a);
    // Apply identical row operations to both halves of [A | I].
    for (int k = 0; k < n; ++k) {
        const int p = pivotRow(a, scales, k);
        if (p < 0) throw std::invalid_argument("Singular matrix");
        if (p != k) {
            a.swapRows(k, p);
            right.swapRows(k, p);
            std::swap(scales[k], scales[p]);
        }
        const Value pivot = a(k, k);
        for (int c = 0; c < n; ++c) {
            a(k, c) /= pivot;
            right(k, c) /= pivot;
        }
        a(k, k) = 1.0f;
        for (int r = 0; r < n; ++r) {
            if (r == k) continue;
            const Value factor = a(r, k);
            for (int c = 0; c < n; ++c) {
                a(r, c) = reducedEntry(a(r, c), factor * a(k, c));
                right(r, c) -= factor * right(k, c);
            }
            a(r, k) = 0.0f;
        }
    }
    // A dependent row can leave a nonzero pivot through float round-off.
    // Reject an unusable inverse if A * right is far from the identity.
    const Matrix check = multiply(original, right);
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            const Value expected = (r == c) ? 1.0f : 0.0f;
            if (!(std::abs(check(r, c) - expected) <= 0.01f))
                throw std::invalid_argument("Unstable inverse");
        }
    }
    return right;
}

Matrix divide(const Matrix& a, const Matrix& b) {
    if (!b.square() || a.cols() != b.rows())
        throw std::invalid_argument("Incompatible division");
    return multiply(a, inverse(b));
}

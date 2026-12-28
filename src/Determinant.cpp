#include "Matrix.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

// Use a relative scale so a whole row of small entries remains usable.
std::vector<float> rowScales(const Matrix& a) {
    std::vector<float> scales(a.rows(), 0.0f);
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c)
            scales[r] = std::max(scales[r], std::abs(a(r, c)));
    return scales;
}

int pivotRow(const Matrix& a, const std::vector<float>& scales, int col) {
    int best = -1;
    float highest = 0.0f;
    for (int r = col; r < a.rows(); ++r) {
        if (scales[r] == 0.0f) continue;
        const float score = std::abs(a(r, col)) / scales[r];
        if (score > highest) {
            best = r;
            highest = score;
        }
    }
    return best;
}

// Only suppress tiny round-off caused by cancellation during elimination.
// A small entry that is not affected by elimination must stay nonzero.
Value reducedEntry(Value oldValue, Value correction) {
    const Value diff = oldValue - correction;
    const float tolerance = 2.0f * std::numeric_limits<float>::epsilon() * std::abs(oldValue);
    return std::abs(diff) <= tolerance ? Value{} : diff;
}

Value determinant(Matrix a) {
    if (!a.square()) throw std::invalid_argument("Non-square determinant");
    std::vector<float> scales = rowScales(a);
    // A matrix with integer components has an integer real and imaginary determinant.
    bool integral = true;
    for (int r = 0; r < a.rows(); ++r) {
        for (int c = 0; c < a.cols(); ++c) {
            const Value v = a(r, c);
            if (v.real() != std::round(v.real()) || v.imag() != std::round(v.imag()))
                integral = false;
        }
    }
    Value det = 1.0f;
    for (int k = 0; k < a.rows(); ++k) {
        const int p = pivotRow(a, scales, k);
        if (p < 0) return Value(0.0f, 0.0f);
        if (p != k) {
            a.swapRows(k, p);
            std::swap(scales[k], scales[p]);
            det = -det;
        }
        const Value pivot = a(k, k);
        det *= pivot;
        // Row replacement preserves the determinant. Eliminate below the pivot.
        for (int r = k + 1; r < a.rows(); ++r) {
            const Value factor = a(r, k) / pivot;
            a(r, k) = 0.0f;
            for (int c = k + 1; c < a.cols(); ++c)
                a(r, c) = reducedEntry(a(r, c), factor * a(k, c));
        }
    }
    if (integral)
        return Value(std::round(det.real()), std::round(det.imag()));
    return det;
}

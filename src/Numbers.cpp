#include "Matrix.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

static float parseReal(const std::string& token) {
    std::istringstream input(token);
    float value = 0.0f;
    if (!(input >> std::noskipws >> value) || !input.eof() || !std::isfinite(value))
        throw std::invalid_argument("Invalid number");
    return value;
}

Value parseValue(const std::string& token) {
    const std::size_t unit = token.find_first_of("iIjJ");
    if (unit == std::string::npos) return Value(parseReal(token), 0.0f);
    if (token.find_first_of("iIjJ", unit + 1) != std::string::npos)
        throw std::invalid_argument("Repeated imaginary unit");

    // A sign in an exponent (1e-3) does not separate the two components.
    std::size_t split = 0;
    for (std::size_t k = 1; k < token.size(); ++k) {
        if ((token[k] == '+' || token[k] == '-') &&
            token[k - 1] != 'e' && token[k - 1] != 'E') {
            split = k;
            break;
        }
    }
    const float real = (split == 0) ? 0.0f : parseReal(token.substr(0, split));
    std::string imag = token.substr(split);
    const std::size_t first = (imag[0] == '+' || imag[0] == '-') ? 1 : 0;
    // Recognize both coefficient-first (3-2i) and unit-first (3-j2) forms.
    if (unit == token.size() - 1)
        imag.pop_back();
    else if (unit == split + first)
        imag.erase(first, 1);
    else
        throw std::invalid_argument("Misplaced imaginary unit");
    if (imag.empty() || imag == "+" || imag == "-") imag += '1';
    return Value(real, parseReal(imag));
}

static std::string formatReal(float value) {
    if (!std::isfinite(value)) throw std::overflow_error("Non-finite result");
    std::ostringstream out;
    out << std::fixed << std::setprecision(4) << value;
    std::string text = out.str();
    while (text.back() == '0') text.pop_back();
    if (text.back() == '.') text.pop_back();
    return (text == "-0") ? "0" : text;
}

std::string formatValue(Value x) {
    const std::string real = formatReal(x.real());
    const std::string imag = formatReal(x.imag());
    if (imag == "0") return real;
    if (real == "0") return imag + "i";
    return real + (imag[0] == '-' ? "" : "+") + imag + "i";
}

std::string formatMatrix(const Matrix& a) {
    std::string result = "[";
    for (int r = 0; r < a.rows(); ++r) {
        if (r > 0) result += ';';
        for (int c = 0; c < a.cols(); ++c) {
            if (c > 0) result += ' ';
            result += formatValue(a(r, c));
        }
    }
    return result + ']';
}

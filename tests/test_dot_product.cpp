#include "dot_product.h"
#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    using tiny_llm::dot_product;
    int failures = 0;
    auto check = [&](const char* name, const std::function<bool()>& test) {
        try {
            if (test()) { std::cout << "PASS " << name << '\n'; return; }
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
        ++failures;
        std::cerr << "FAIL " << name << '\n';
    };
    check("Positive vectors", [] { return dot_product({1, 2, 3}, {4, 5, 6}) == 32; });
    check("signed vectors", [] { return dot_product({-2, 3}, {4, -1}) == -11; });
    check("empty vectors", [] { return dot_product({}, {}) == 0; });
    check("fractional vectors", [] { return std::abs(dot_product({0.5f, 1.5f}, {2, 3}) - 5.5f) < 1e-6f; });
    check("mismatched dimensions", [] {
        try { dot_product({1}, {1, 2}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });
    return failures == 0 ? 0 : 1;
}

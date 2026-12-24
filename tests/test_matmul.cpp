#include "matmul.h"
#include <vector>
#include <stdexcept>
#include <functional>
#include <iostream>
#include <cmath>

using Matrix = std::vector<std::vector<float>>;
using MatmulFn = std::function<Matrix(const Matrix&, const Matrix&)>;

int run_matmul_tests(MatmulFn matmul){
    int fails=0;
    auto one_test = [&](const char* name , const std::function<bool()>& test){
        try{
            if(test()){std::cout << "PASS " << name << '\n'; return; }
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
        ++fails;
        std::cerr << "FAIL " << name << '\n';
    };

    one_test("mismatched dimensions", [&] {
        try { matmul({{1,2,3}, {1, 2,3}},{{1,2,3}, {1, 2,3}}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });

    one_test("rectangular matrices", [&] {
        return matmul({{1, 2, 3}, {4, 5, 6}}, {{7, 8}, {9, 10}, {11, 12}})
            == std::vector<std::vector<float>>{{58, 64}, {139, 154}};
    });

    one_test("identity matrix", [&] {
        return matmul({{1, 0}, {0, 1}}, {{3, -5, 0}, {2, 4, 7}})
            == std::vector<std::vector<float>>{{3, -5, 0}, {2, 4, 7}};
    });

    one_test("signed values", [&] {
        return matmul({{-2, 3}, {4, -1}}, {{2, -3}, {-3, 5}})
            == std::vector<std::vector<float>>{{-13, 21}, {11, -17}};
    });

    one_test("matrix times column", [&] {
        return matmul({{1, 2, 3}, {4, 5, 6}}, {{1}, {2}, {3}})
            == std::vector<std::vector<float>>{{14}, {32}};
    });

    one_test("column times row", [&] {
        return matmul({{2}, {-3}}, {{4, 5, 0}})
            == std::vector<std::vector<float>>{{8, 10, 0}, {-12, -15, 0}};
    });

    one_test("fractional values", [&] {
        const auto result = matmul({{0.1f, 0.2f}}, {{0.3f}, {0.4f}});
        return result.size() == 1 && result[0].size() == 1
            && std::abs(result[0][0] - 0.11f) < 1e-6f;
    });

    one_test("zero matrix", [&] {
        return matmul({{0, 0}, {0, 0}}, {{1, 2}, {3, 4}})
            == std::vector<std::vector<float>>{{0, 0}, {0, 0}};
    });

    one_test("ragged left matrix", [&] {
        try { matmul({{1, 2}, {3}}, {{1}, {2}}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });

    one_test("ragged right matrix", [&] {
        try { matmul({{1, 2}}, {{1, 2}, {3}}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });

    one_test("both matrices empty", [&] {
        return matmul({}, {}).empty();
    });

    one_test("zero output columns", [&] {
        return matmul({{1, 2}, {3, 4}}, {{}, {}})
            == std::vector<std::vector<float>>{{}, {}};
    });

    return fails;
}

int main() {    
    int fails = 0;
    
    fails+=run_matmul_tests(tiny_llm::matmul);
    fails+=run_matmul_tests(tiny_llm::matmul_ijk);
    
    return fails == 0 ? 0 : 1;
}

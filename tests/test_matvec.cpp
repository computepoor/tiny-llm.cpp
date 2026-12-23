#include "matvec.h"
#include <stdexcept>
#include <vector>
#include <functional>
#include <iostream>
#include <cmath>

int main() {
    using tiny_llm::matvec;
    int fails  = 0;
    auto check = [&](const char* testname,const std::function<bool()>& test){
        try{
            if(test()){std::cout << "PASS " << testname << '\n'; return; }
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
        ++fails;
        std::cerr << "FAIL " << testname << '\n';
    };

    check("mismatched dimensions", [] {
        try { matvec({{1,2}, {1, 2}},{1,2,3,4}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });

    check("rectangular matrix", [] {
        return matvec({{1, 2, 3}, {4, 5, 6}}, {1, 2, 3})
            == std::vector<float>{14, 32};
    });

    check("identity matrix", [] {
        return matvec({{1, 0}, {0, 1}}, {3, -5})
            == std::vector<float>{3, -5};
    });

    check("signed values", [] {
        return matvec({{-2, 3}, {4, -1}}, {2, -3})
            == std::vector<float>{-13, 11};
    });

    check("single column", [] {
        return matvec({{2}, {-3}, {0}}, {4})
            == std::vector<float>{8, -12, 0};
    });

    check("fractional values", [] {
        const auto result = matvec({{0.1f, 0.2f}}, {0.3f, 0.4f});
        return result.size() == 1 && std::abs(result[0] - 0.11f) < 1e-6f;
    });

    check("empty matrix", [] {
        return matvec({}, {}).empty();
    });

    check("zero columns", [] {
        return matvec({{}, {}}, {}) == std::vector<float>{0, 0};
    });

    check("shorter vector than row", [] {
        try { matvec({{1, 2, 3}}, {1, 2}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });

    check("ragged matrix", [] {
        try { matvec({{1, 2}, {3}}, {1, 2}); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    });

    return fails == 0 ? 0 : 1;
}

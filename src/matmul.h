#pragma once
#include <vector>

namespace tiny_llm {
    using Matrix=std::vector<std::vector<float>>; 
    bool areBothEmpty(const tiny_llm::Matrix& a, const tiny_llm::Matrix& b);
    Matrix matmul(
        const Matrix& a,
        const Matrix& b);

    Matrix matmul_ijk(
        const Matrix& a,
        const Matrix& b);

}

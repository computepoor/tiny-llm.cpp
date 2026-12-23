#pragma once
#include <vector>

namespace tiny_llm {
std::vector<std::vector<float>> matmul(
    const std::vector<std::vector<float>>& a,
    const std::vector<std::vector<float>>& b);
}

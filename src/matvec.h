#pragma once
#include <vector>

namespace tiny_llm {
std::vector<float> matvec(const std::vector<std::vector<float>>& matrix,
                          const std::vector<float>& vector);
}

#include "matmul.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using Matrix = std::vector<std::vector<float>>;

Matrix random_matrix(std::size_t size, std::mt19937& generator) {
    std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);
    Matrix matrix(size, std::vector<float>(size));
    for (auto& row : matrix) {
        for (float& value : row) {
            value = distribution(generator);
        }
    }
    return matrix;
}

int main() {
    const std::vector<std::size_t> sizes = {64, 128, 256, 512, 1024};
    constexpr int repetitions = 5;
    std::mt19937 generator(42);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Size\tMedian (ms)\tGFLOPS\n";

    for (std::size_t size : sizes) {
        const Matrix a = random_matrix(size, generator);
        const Matrix b = random_matrix(size, generator);

        // Warm up
        float check = 0.0f;
        const Matrix warmup = tiny_llm::matmul(a, b);
        std::vector<double> durations_ms;
        durations_ms.reserve(repetitions);

        for (int run = 0; run < repetitions; ++run) {
            const auto start = std::chrono::steady_clock::now();
            const Matrix result = tiny_llm::matmul(a, b);
            const auto end = std::chrono::steady_clock::now();
            const std::chrono::duration<double, std::milli> elapsed = end - start;
            durations_ms.push_back(elapsed.count());
            check+=result[0][0];
        }

        std::sort(durations_ms.begin(), durations_ms.end());
        const double median_ms = (durations_ms.size() % 2 == 1)
            ? durations_ms[durations_ms.size() / 2]
            : 0.5 * (durations_ms[durations_ms.size() / 2 - 1] + durations_ms[durations_ms.size() / 2]);

        const double flops = 2.0 * size * size * size;
        const double gflops = (median_ms > 0) ? (flops / (median_ms * 1e6)) : 0;

        std::cout << "size: " << size << " median ms " << median_ms << " median GFlops " << gflops << " sum"<<check<<"\n";
    }
    return 0;
}

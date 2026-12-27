#include "matmul.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>
#include "benchmark_matmul.h"
#include <functional>

using Matrix = tiny_llm::Matrix;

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
void runFunc(
    const std::vector<size_t> &sizes, 
    std::mt19937 &generator,
    const int repetitions,
    const std::function<Matrix(const Matrix&,const Matrix&)>& func
){
    for (std::size_t size : sizes)
    {
        const Matrix a = random_matrix(size, generator);
        const Matrix b = random_matrix(size, generator);

        // Warm up
        float check = 0.0f;
        const Matrix warmup = func(a, b);
        std::vector<double> durations_ms;
        durations_ms.reserve(repetitions);

        for (int run = 0; run < repetitions; ++run)
        {
            const auto start = std::chrono::steady_clock::now();
            const Matrix result = func(a, b);
            const auto end = std::chrono::steady_clock::now();
            const std::chrono::duration<double, std::milli> elapsed = end - start;
            durations_ms.push_back(elapsed.count());
            check += result[0][0];
        }

        printResult(durations_ms, size, check);
    }
}

void printResult(std::vector<double> &durations_ms, size_t size, float check)
{
    std::sort(durations_ms.begin(), durations_ms.end());
    const double median_ms = (durations_ms.size() % 2 == 1)
                                 ? durations_ms[durations_ms.size() / 2]
                                 : 0.5 * (durations_ms[durations_ms.size() / 2 - 1] + durations_ms[durations_ms.size() / 2]);

    const double flops = 2.0 * size * size * size;
    const double gflops = (median_ms > 0) ? (flops / (median_ms * 1e6)) : 0;

    std::cout << "size: " << size << " median ms " << median_ms << " median GFlops " << gflops << " sum" << check << "\n";
}

int main(int argc, char* argv[]) {
    std::vector<std::size_t> sizes = {64, 128, 256, 512, 640, 768, 896, 960, 1000, 1024, 1056};
    const std::string implementation = argc > 1 ? argv[1] : "both";
    if (argc > 4 || (implementation != "both" && implementation != "ikj" && implementation != "ijk")) {
        std::cerr << "Usage: benchmark_matmul [both|ikj|ijk] [size] [repetitions]\n";
        return 1;
    }
    int repetitions = 5;
    if (argc >= 3) {
        try {
            std::size_t end = 0;
            const auto size = std::stoul(argv[2], &end);
            if (argv[2][0] == '-' || size == 0 || end != std::string(argv[2]).size()) {
                throw std::invalid_argument("invalid size");
            }
            sizes = {static_cast<std::size_t>(size)};
        } catch (const std::exception&) {
            std::cerr << "Matrix size must be a positive integer.\n";
            return 1;
        }
    }
    if (argc == 4) {
        try {
            std::size_t end = 0;
            const auto count = std::stoul(argv[3], &end);
            if (argv[3][0] == '-' || count == 0 || count > std::numeric_limits<int>::max()
                || end != std::string(argv[3]).size()) {
                throw std::invalid_argument("invalid repetitions");
            }
            repetitions = static_cast<int>(count);
        } catch (const std::exception&) {
            std::cerr << "Repetitions must be a positive integer.\n";
            return 1;
        }
    }
    std::mt19937 generator(42);
    generator.seed(42);
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Size\tMedian (ms)\tGFLOPS\n";

    if (implementation == "both" || implementation == "ikj") {
        std::cout << "Matmul ikj\n";
        generator.seed(42);
        runFunc(sizes, generator, repetitions,tiny_llm::matmul);
    }
    if (implementation == "both" || implementation == "ijk") {
        std::cout << "Matmul ijk\n";
        generator.seed(42);
        runFunc(sizes, generator, repetitions,tiny_llm::matmul_ijk);
    }
    return 0;
}


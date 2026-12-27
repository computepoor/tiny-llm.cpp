#pragma once
void runtest(const std::vector<size_t> &sizes, std::mt19937 &generator, const int repetitions);

void runFunc(const std::vector<size_t> &sizes, std::mt19937 &generator, const int repetitions);

void printResult(std::vector<double> &durations_ms, size_t size, float check);

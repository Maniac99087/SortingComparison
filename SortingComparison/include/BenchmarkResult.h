#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

struct BenchmarkResult {
    size_t comparisons = 0;
    size_t memory_usage_bytes = 0; // в байтах
    double time_ms = 0.0;
    std::vector<int> sorted_array;
    std::string test_type;
    size_t array_size = 0;
    std::string algorithm_name;

    // Методы
    double getMemoryKB() const;
    std::string getTestTypeRussian() const;
};

// Функции для работы с BenchmarkResult
void printBenchmarkResult(const BenchmarkResult& res);
void showRecentResults(const std::vector<BenchmarkResult>& results, const std::string& title);
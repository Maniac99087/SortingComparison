#pragma once

#include <vector>
#include <string>
#include <chrono>
#include <iostream>
#include <iomanip>

// ====================== Структура для измерений ======================
struct BenchmarkResult {
    size_t comparisons = 0;
    size_t memory_usage_bytes = 0; // в байтах
    double time_ms = 0.0;
    std::vector<int> sorted_array;
    std::string test_type;
    size_t array_size = 0;
    std::string algorithm_name;

    // Вспомогательные методы
    double getMemoryKB() const { return memory_usage_bytes / 1024.0; }
    std::string getTestTypeRussian() const;
};

// ====================== Объявления функций бенчмаркинга ======================
void printBenchmarkResult(const BenchmarkResult& res);
void showRecentResults(const std::vector<BenchmarkResult>& results, const std::string& title);
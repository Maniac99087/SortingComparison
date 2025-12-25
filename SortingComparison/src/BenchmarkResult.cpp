#include "../include/BenchmarkResult.h"
#include "../include/ArrayUtils.h"
#include <iostream>
#include <iomanip>

double BenchmarkResult::getMemoryKB() const {
    return memory_usage_bytes / 1024.0;
}

std::string BenchmarkResult::getTestTypeRussian() const {
    if (test_type == "random_standard") return "Случайные данные";
    if (test_type == "manual_input") return "Ручной ввод";
    return test_type;
}

void printBenchmarkResult(const BenchmarkResult& res) {
    std::cout << "\n=== Результаты " << res.algorithm_name << " ===" << std::endl;
    std::cout << "Тип теста: " << res.getTestTypeRussian() << std::endl;
    std::cout << "Размер массива: " << res.array_size << std::endl;
    std::cout << "Время выполнения: " << std::fixed << std::setprecision(3) << res.time_ms << " мс" << std::endl;
    std::cout << "Количество сравнений: " << res.comparisons << std::endl;
    std::cout << "Память (байт): " << res.memory_usage_bytes << std::endl;
    std::cout << "Память (КБ): " << std::fixed << std::setprecision(2) << res.getMemoryKB() << std::endl;
    std::cout << "Отсортированный массив: ";
    printArray(res.sorted_array);
}

void showRecentResults(const std::vector<BenchmarkResult>& results, const std::string& title) {
    if (results.empty()) {
        std::cout << "Нет данных для отображения." << std::endl;
        return;
    }

    std::cout << "\n=== " << title << " ===" << std::endl;
    std::cout << std::left << std::setw(5) << "№"
        << std::setw(25) << "Алгоритм"
        << std::setw(15) << "Размер"
        << std::setw(15) << "Время (мс)"
        << std::setw(20) << "Сравнения"
        << std::setw(15) << "Память (КБ)" << std::endl;
    std::cout << std::string(95, '-') << std::endl;

    for (size_t i = 0; i < results.size(); i++) {
        const auto& res = results[i];
        std::cout << std::left << std::setw(5) << i + 1
            << std::setw(25) << res.algorithm_name
            << std::setw(15) << res.array_size
            << std::setw(15) << std::fixed << std::setprecision(3) << res.time_ms
            << std::setw(20) << res.comparisons
            << std::setw(15) << std::fixed << std::setprecision(2) << res.getMemoryKB()
            << std::endl;
    }
}
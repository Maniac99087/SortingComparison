#pragma once

#include "../include/BenchmarkResult.h"
#include <vector>
#include <string>
#include <chrono>
#include <cmath>

class MergeSort {
public:
    static BenchmarkResult sort(std::vector<int>& arr, const std::string& test_type = "unknown");

private:
    static void mergeSort(std::vector<int>& arr, int left, int right, BenchmarkResult& res);
    static void merge(std::vector<int>& arr, int left, int mid, int right, BenchmarkResult& res);
    static size_t calculateMemoryUsage(size_t array_size);
};
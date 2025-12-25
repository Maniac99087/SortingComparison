#pragma once

#include <vector>
#include <string>
#include <cmath>
#include "../include/benchmark.h"

// ====================== Merge Sort ======================
class MergeSort {
public:
    static BenchmarkResult sort(std::vector<int>& arr, const std::string& test_type = "unknown");

private:
    static void mergeSort(std::vector<int>& arr, int left, int right, BenchmarkResult& res);
    static void merge(std::vector<int>& arr, int left, int mid, int right, BenchmarkResult& res);
    static size_t calculateMemoryUsage(size_t array_size);
};

// ====================== Timsort ======================
class Timsort {
public:
    static const int MIN_RUN = 32;
    static BenchmarkResult sort(std::vector<int>& arr, const std::string& test_type = "unknown");

private:
    static void insertionSort(std::vector<int>& arr, int left, int right, BenchmarkResult& res);
    static void merge(std::vector<int>& arr, int left, int mid, int right, BenchmarkResult& res);
    static size_t calculateMemoryUsage(size_t array_size);
};
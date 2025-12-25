#include "../include/Timsort.h"
#include <chrono>
#include <algorithm>

size_t Timsort::calculateMemoryUsage(size_t array_size) {
    size_t base_memory = array_size * sizeof(int);
    size_t temp_memory = array_size * sizeof(int);
    size_t run_stack_memory = (array_size / MIN_RUN + 1) * 100;
    size_t gallop_memory = 1000;
    return base_memory + temp_memory + run_stack_memory + gallop_memory;
}

BenchmarkResult Timsort::sort(std::vector<int>& arr, const std::string& test_type) {
    BenchmarkResult result;
    result.test_type = test_type;
    result.array_size = arr.size();
    result.algorithm_name = "Timsort (Гибридная сортировка)";

    auto start = std::chrono::high_resolution_clock::now();

    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n; i += MIN_RUN) {
        insertionSort(arr, i, std::min(i + MIN_RUN - 1, n - 1), result);
    }

    for (int size = MIN_RUN; size < n; size = 2 * size) {
        for (int left = 0; left < n; left += 2 * size) {
            int mid = left + size - 1;
            int right = std::min(left + 2 * size - 1, n - 1);
            if (mid < right) {
                merge(arr, left, mid, right, result);
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    result.time_ms = std::chrono::duration<double, std::milli>(end - start).count();
    result.memory_usage_bytes = calculateMemoryUsage(arr.size());
    result.sorted_array = arr;

    return result;
}

void Timsort::insertionSort(std::vector<int>& arr, int left, int right, BenchmarkResult& res) {
    for (int i = left + 1; i <= right; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            res.comparisons++;
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void Timsort::merge(std::vector<int>& arr, int left, int mid, int right, BenchmarkResult& res) {
    int len1 = mid - left + 1, len2 = right - mid;
    std::vector<int> L(len1), R(len2);
    for (int i = 0; i < len1; i++) L[i] = arr[left + i];
    for (int i = 0; i < len2; i++) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < len1 && j < len2) {
        res.comparisons++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < len1) arr[k++] = L[i++];
    while (j < len2) arr[k++] = R[j++];
}
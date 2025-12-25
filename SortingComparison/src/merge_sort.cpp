#include "../include/MergeSort.h"
#include <chrono>
#include <cmath>

size_t MergeSort::calculateMemoryUsage(size_t array_size) {
    size_t base_memory = array_size * sizeof(int); // исходный массив
    size_t temp_memory = array_size * sizeof(int); // временный массив
    size_t stack_memory = static_cast<size_t>(log2(array_size + 1)) * 100; // оценка стека
    return base_memory + temp_memory + stack_memory;
}

BenchmarkResult MergeSort::sort(std::vector<int>& arr, const std::string& test_type) {
    BenchmarkResult result;
    result.test_type = test_type;
    result.array_size = arr.size();
    result.algorithm_name = "Merge Sort (Сортировка слиянием)";

    auto start = std::chrono::high_resolution_clock::now();
    mergeSort(arr, 0, static_cast<int>(arr.size()) - 1, result);
    auto end = std::chrono::high_resolution_clock::now();

    result.time_ms = std::chrono::duration<double, std::milli>(end - start).count();
    result.memory_usage_bytes = calculateMemoryUsage(arr.size());
    result.sorted_array = arr;

    return result;
}

void MergeSort::mergeSort(std::vector<int>& arr, int left, int right, BenchmarkResult& res) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, res);
        mergeSort(arr, mid + 1, right, res);
        merge(arr, left, mid, right, res);
    }
}

void MergeSort::merge(std::vector<int>& arr, int left, int mid, int right, BenchmarkResult& res) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    std::vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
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

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}
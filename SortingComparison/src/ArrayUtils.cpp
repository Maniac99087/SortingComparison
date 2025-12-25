#include "../include/ArrayUtils.h"
#include <iostream>
#include <sstream>
#include <random>

std::vector<int> generateRandomArray(size_t size, int min, int max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(min, max);
    std::vector<int> arr(size);
    for (size_t i = 0; i < size; i++) {
        arr[i] = dis(gen);
    }
    return arr;
}

std::vector<int> parseArrayFromString(const std::string& input) {
    std::stringstream ss(input);
    std::vector<int> arr;
    int num;

    while (ss >> num) {
        arr.push_back(num);
    }

    return arr;
}

void printArray(const std::vector<int>& arr, size_t limit) {
    std::cout << "[";
    for (size_t i = 0; i < std::min(arr.size(), limit); i++) {
        std::cout << arr[i];
        if (i < std::min(arr.size(), limit) - 1) std::cout << ", ";
    }
    if (arr.size() > limit) std::cout << ", ...";
    std::cout << "]" << std::endl;
}
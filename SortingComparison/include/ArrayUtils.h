#pragma once

#include <vector>
#include <string>
#include <random>

// Генерация массивов
std::vector<int> generateRandomArray(size_t size, int min = 1, int max = 10000);
std::vector<int> parseArrayFromString(const std::string& input);

// Вывод массивов
void printArray(const std::vector<int>& arr, size_t limit = 20);
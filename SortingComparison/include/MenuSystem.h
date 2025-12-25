#pragma once

#include "../include/BenchmarkResult.h"
#include "../include/MergeSort.h"
#include "../include/Timsort.h"
#include "../include/ArrayUtils.h"
#include "../include/FileExporter.h"
#include <vector>
#include <string>

class MenuSystem {
public:
    MenuSystem() = default;
    void run();

private:
    std::vector<BenchmarkResult> standardResults;
    std::vector<BenchmarkResult> manualResults;

    void showMainMenu();
    void runStandardTests();
    void runManualTest();
    void saveAllResultsMenu();
    void showAllRecentResults();

    // Вспомогательные методы
    void clearInputBuffer();
    bool askYesNo(const std::string& question);
    std::string getFilenameFromUser(const std::string& prompt);
};
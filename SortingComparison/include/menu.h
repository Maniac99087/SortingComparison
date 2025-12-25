#pragma once

#include <vector>
#include <string>
#include "../include/benchmark.h"

// ====================== Меню и тестирование ======================
class MenuSystem {
public:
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
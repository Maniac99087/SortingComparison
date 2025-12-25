#pragma once

#include "../include/BenchmarkResult.h"
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

class FileExporter {
public:
    static void saveResultsToCSV(const std::vector<BenchmarkResult>& results,
        const std::string& filename,
        const std::string& test_name = "Тест");

private:
    static std::string formatForCSV(double value);
};

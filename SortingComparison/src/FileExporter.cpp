#include "../include/FileExporter.h"
#include <fstream>
#include <locale>
#include <iomanip>
#include <algorithm>

std::string FileExporter::formatForCSV(double value) {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << value;
    return ss.str();
}

void FileExporter::saveResultsToCSV(const std::vector<BenchmarkResult>& results,
    const std::string& filename,
    const std::string& test_name) {

    fs::create_directory("results");
    std::string full_path = "results/" + filename;
    std::ofstream file(full_path);

    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл " << full_path << std::endl;
        return;
    }

    // Не используем локаль вообще
    file.imbue(std::locale("C")); // Английская локаль с точкой

    // Заголовки
    file << "\"№\";\"Название теста\";\"Алгоритм сортировки\";\"Тип данных\";\"Размер массива\";"
        << "\"Время (мс)\";\"Количество сравнений\";\"Память (байт)\";\"Память (КБ)\";"
        << "\"Первые 10 элементов\"\n";

    for (size_t i = 0; i < results.size(); i++) {
        const auto& res = results[i];

        // Преобразуем память в строку с явным указанием единиц измерения
        std::string memory_kb = std::to_string(static_cast<int>(res.getMemoryKB())) + " KB";

        file << "\"" << i + 1 << "\";"
            << "\"" << test_name << "\";"
            << "\"" << res.algorithm_name << "\";"
            << "\"" << res.getTestTypeRussian() << "\";"
            << "\"" << res.array_size << "\";"
            << "\"" << std::fixed << std::setprecision(3) << res.time_ms << "\";"
            << "\"" << res.comparisons << "\";"
            << "\"" << res.memory_usage_bytes << "\";"
            << "\"" << memory_kb << "\";"
            << "\"";

        for (size_t j = 0; j < std::min(res.sorted_array.size(), static_cast<size_t>(10)); j++) {
            file << res.sorted_array[j];
            if (j < std::min(res.sorted_array.size(), static_cast<size_t>(10)) - 1) file << ", ";
        }
        if (res.sorted_array.size() > 10) file << ", ...";
        file << "\"\n";
    }

    file.close();
    std::cout << "\n✓ Результаты сохранены в файл: " << full_path << std::endl;
    std::cout << "В Excel: Файл → Открыть → Выберите файл → Разделитель: ;" << std::endl;
}
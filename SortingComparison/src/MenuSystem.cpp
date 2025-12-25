#include "../include/MenuSystem.h"
#include <iostream>
#include <limits>

void MenuSystem::clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool MenuSystem::askYesNo(const std::string& question) {
    std::cout << question << " (y/n): ";
    char answer;
    std::cin >> answer;
    clearInputBuffer();
    return answer == 'y' || answer == 'Y';
}

std::string MenuSystem::getFilenameFromUser(const std::string& prompt) {
    std::cout << prompt;
    std::string filename;
    std::cin >> filename;
    clearInputBuffer();
    return filename;
}

void MenuSystem::runStandardTests() {
    std::vector<size_t> sizes = { 100, 500, 1000, 5000, 10000 };
    std::cout << "\n=== Запуск стандартных тестов (случайные данные) ===" << std::endl;

    standardResults.clear();

    for (size_t size : sizes) {
        std::cout << "\n--- Тест с размером массива: " << size << " ---" << std::endl;

        auto arr = generateRandomArray(size);
        auto arr_copy = arr;

        std::cout << "Сортировка Merge Sort..." << std::endl;
        auto resMerge = MergeSort::sort(arr, "random_standard");
        standardResults.push_back(resMerge);

        std::cout << "Сортировка Timsort..." << std::endl;
        auto resTim = Timsort::sort(arr_copy, "random_standard");
        standardResults.push_back(resTim);

        printBenchmarkResult(resMerge);
        printBenchmarkResult(resTim);
    }

    std::cout << "\n=== Стандартные тесты завершены ===" << std::endl;

    if (askYesNo("\nСохранить результаты тестов в файл?")) {
        std::string filename = getFilenameFromUser("Введите имя файла (без расширения): ");
        FileExporter::saveResultsToCSV(standardResults, filename + ".csv", "Стандартные тесты");
    }
}

void MenuSystem::runManualTest() {
    std::cout << "\n=== Ручное тестирование ===" << std::endl;
    std::cout << "Введите элементы массива через пробел (например: 5 3 8 1 9): ";

    std::string line;
    clearInputBuffer();
    std::getline(std::cin, line);

    if (line.empty()) {
        std::cout << "Ошибка: ввод пуст!" << std::endl;
        return;
    }

    std::vector<int> arr = parseArrayFromString(line);

    if (arr.empty()) {
        std::cout << "Ошибка: массив пуст!" << std::endl;
        return;
    }

    std::cout << "\nИсходный массив (" << arr.size() << " элементов): ";
    printArray(arr);

    auto arr_copy = arr;

    std::cout << "\nВыполняется сортировка Merge Sort..." << std::endl;
    auto resMerge = MergeSort::sort(arr, "manual_input");

    std::cout << "Выполняется сортировка Timsort..." << std::endl;
    auto resTim = Timsort::sort(arr_copy, "manual_input");

    std::cout << "\n=== РЕЗУЛЬТАТЫ РУЧНОГО ТЕСТИРОВАНИЯ ===" << std::endl;
    printBenchmarkResult(resMerge);
    printBenchmarkResult(resTim);

    manualResults.clear();
    manualResults.push_back(resMerge);
    manualResults.push_back(resTim);

    if (askYesNo("\nСохранить результаты ручного теста в файл?")) {
        std::string filename = getFilenameFromUser("Введите имя файла (без расширения): ");
        FileExporter::saveResultsToCSV(manualResults, filename + ".csv", "Ручной тест");
    }
}

void MenuSystem::saveAllResultsMenu() {
    std::cout << "\n=== Сохранение результатов ===" << std::endl;
    std::cout << "1. Сохранить стандартные тесты" << std::endl;
    std::cout << "2. Сохранить ручные тесты" << std::endl;
    std::cout << "3. Сохранить все тесты в один файл" << std::endl;
    std::cout << "Выберите: ";

    int save_choice;
    std::cin >> save_choice;
    clearInputBuffer();

    switch (save_choice) {
    case 1:
        if (!standardResults.empty()) {
            std::string filename = getFilenameFromUser("Введите имя файла (без расширения): ");
            FileExporter::saveResultsToCSV(standardResults, filename + ".csv", "Стандартные тесты");
        }
        else {
            std::cout << "Нет данных стандартных тестов." << std::endl;
        }
        break;
    case 2:
        if (!manualResults.empty()) {
            std::string filename = getFilenameFromUser("Введите имя файла (без расширения): ");
            FileExporter::saveResultsToCSV(manualResults, filename + ".csv", "Ручные тесты");
        }
        else {
            std::cout << "Нет данных ручных тестов." << std::endl;
        }
        break;
    case 3: {
        std::vector<BenchmarkResult> all_results;
        all_results.insert(all_results.end(), standardResults.begin(), standardResults.end());
        all_results.insert(all_results.end(), manualResults.begin(), manualResults.end());

        if (!all_results.empty()) {
            std::string filename = getFilenameFromUser("Введите имя файла (без расширения): ");
            FileExporter::saveResultsToCSV(all_results, filename + ".csv", "Все тесты");
        }
        else {
            std::cout << "Нет данных для сохранения." << std::endl;
        }
        break;
    }
    default:
        std::cout << "Неверный выбор." << std::endl;
    }
}

void MenuSystem::showAllRecentResults() {
    std::cout << "\n=== Последние результаты ===" << std::endl;
    if (!standardResults.empty()) {
        showRecentResults(standardResults, "Стандартные тесты");
    }
    if (!manualResults.empty()) {
        showRecentResults(manualResults, "Ручные тесты");
    }
}

void MenuSystem::showMainMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "     СИСТЕМА ТЕСТИРОВАНИЯ АЛГОРИТМОВ     " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Стандартные тесты (случайные данные)" << std::endl;
    std::cout << "2. Ручной ввод массива для сортировки" << std::endl;
    std::cout << "3. Сохранить результаты в файл" << std::endl;
    std::cout << "4. Показать последние результаты" << std::endl;
    std::cout << "5. Выход" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Выберите опцию (1-5): ";
}

void MenuSystem::run() {
    int choice;

    do {
        showMainMenu();

        if (!(std::cin >> choice)) {
            clearInputBuffer();
            std::cout << "Неверный ввод. Пожалуйста, введите число от 1 до 5." << std::endl;
            continue;
        }

        switch (choice) {
        case 1:
            runStandardTests();
            break;
        case 2:
            runManualTest();
            break;
        case 3:
            saveAllResultsMenu();
            break;
        case 4:
            showAllRecentResults();
            break;
        case 5:
            std::cout << "\nВыход из программы. Результаты сохранены в папке 'results/'." << std::endl;
            break;
        default:
            std::cout << "Неверный выбор. Пожалуйста, введите число от 1 до 5." << std::endl;
        }

    } while (choice != 5);
}
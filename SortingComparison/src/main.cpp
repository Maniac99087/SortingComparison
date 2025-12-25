#include <iostream>
#include <locale>
#include "../include/MenuSystem.h"

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        MenuSystem menu;
        menu.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
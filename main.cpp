#include <iostream>
#include <windows.h>
#include "csv_parser.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::vector<std::vector<std::string>> data;

    if (!csv::loadCSV("input.txt", data)) {
        std::cout << "Ошибка: input.txt не найден!\n";
        return 1;
    }

    csv::writeOutput("output.txt", data);
    std::cout << "Готово! Результат сохранён в output.txt\n";
}

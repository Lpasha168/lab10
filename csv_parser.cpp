#include "csv_parser.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <iostream>

namespace csv {

    // Подсчёт длины строки UTF-8 (а не байтов!)
    size_t utf8_length(const std::string& s) {
        size_t count = 0;
        for (unsigned char c : s)
            if ((c & 0xC0) != 0x80)
                count++;
        return count;
    }

    std::vector<std::string> splitCSV(const char* line) {
        std::vector<std::string> result;
        std::string cur = "";
        bool inQuotes = false;

        for (int i = 0; line[i] != '\0'; i++) {
            char c = line[i];
            if (c == '"') inQuotes = !inQuotes;
            else if (c == ',' && !inQuotes) { result.push_back(cur); cur = ""; }
            else cur.push_back(c);
        }
        result.push_back(cur);
        return result;
    }

    std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t");
        size_t end = str.find_last_not_of(" \t");
        if (start == std::string::npos) return "";
        return str.substr(start, end - start + 1);
    }

    std::string removeQuotes(const std::string& s) {
        if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
            return s.substr(1, s.size() - 2);
        return s;
    }

    bool loadCSV(const std::string& filename,
        std::vector<std::vector<std::string>>& data)
    {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string line;
        while (std::getline(file, line)) {
            std::vector<std::string> row = splitCSV(line.c_str());
            for (auto& col : row)
                col = trim(removeQuotes(trim(col)));
            data.push_back(row);
        }
        return true;
    }

    void writeOutput(const std::string& filename,
        const std::vector<std::vector<std::string>>& data)
    {
        std::ofstream out(filename, std::ios::binary);
        out << "\xEF\xBB\xBF"; // UTF-8 BOM

        int rows = data.size() - 1;
        int cols = data[0].size();

        out << "Разбор CSV-файла:\n\n";
        out << "Количество строк: " << rows << " (без заголовка)\n";
        out << "Количество столбцов: " << cols << "\n\n";

        out << "Заголовки: ";
        for (int i = 0; i < cols; i++) {
            out << data[0][i];
            if (i != cols - 1) out << ", ";
        }

        out << "\n\nДанные:\n\n";

        int widths[10]{};
        for (int j = 0; j < cols; j++) {
            for (int i = 0; i < data.size(); i++)
                widths[j] = std::max(widths[j], (int)utf8_length(data[i][j]));
            widths[j] += 2;
        }

        // вывод заголовков
        out << "│";
        for (int j = 0; j < cols; j++) {
            int diff = data[0][j].size() - utf8_length(data[0][j]);
            out << " " << std::left << std::setw(widths[j] + diff) << data[0][j] << "│";
        }
        out << "\n";

        // вывод строк
        for (int i = 1; i < data.size(); i++) {
            out << "│";
            for (int j = 0; j < cols; j++) {
                int diff = data[i][j].size() - utf8_length(data[i][j]);
                out << " " << std::left << std::setw(widths[j] + diff) << data[i][j] << "│";
            }
            out << "\n";
        }

        // статистика
        std::vector<int> salary;
        for (int i = 1; i < data.size(); i++) salary.push_back(std::stoi(data[i][3]));

        auto [mn, mx] = std::minmax_element(salary.begin(), salary.end());
        double avg = 0; for (int v : salary) avg += v; avg /= salary.size();

        out << "\nСтатистика по столбцу \"Зарплата\":\n";
        out << "Минимум: " << *mn << "\n";
        out << "Максимум: " << *mx << "\n";
        out << "Среднее: " << (int)avg << "\n";
    }
}

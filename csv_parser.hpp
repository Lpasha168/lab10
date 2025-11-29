#pragma once

#include <string>
#include <vector>

namespace csv {

    std::vector<std::string> splitCSV(const char* line);
    std::string trim(const std::string& str);
    std::string removeQuotes(const std::string& str);

    bool loadCSV(const std::string& filename,
        std::vector<std::vector<std::string>>& data);

    void writeOutput(const std::string& filename,
        const std::vector<std::vector<std::string>>& data);
}

#pragma once

#include <string>
#include <vector>

class FileManager {
public:
    FileManager() = default;

    std::vector<std::string> loadLines(const std::string& filePath) const;
    void saveLines(const std::string& filePath, const std::vector<std::string>& lines) const;
};
 
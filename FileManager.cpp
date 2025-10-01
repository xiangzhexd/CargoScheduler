// FileManager.cpp
#include "FileManager.h"
#include <fstream>
#include <stdexcept>

std::vector<std::string> FileManager::loadLines(const std::string& filePath) const {
    std::ifstream file(filePath);
    if (!file) {
        throw std::runtime_error("Failed to open for reading: " + filePath);
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            lines.push_back(std::move(line));
        }
    }
    return lines;
}

void FileManager::saveLines(const std::string& filePath,
    const std::vector<std::string>& lines) const {
    std::ofstream file(filePath);
    if (!file) {
        throw std::runtime_error("Failed to open for writing: " + filePath);
    }

    for (const auto& line : lines) {
        file << line << '\n';
    }
}

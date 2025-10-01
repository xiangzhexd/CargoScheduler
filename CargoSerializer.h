#pragma once

#include <string>
#include <vector>
#include <memory>
#include "ICargo.h"

class FileManager;
class CsvParser;

class CargoSerializer {
public:
    explicit CargoSerializer(FileManager& fileMgr, CsvParser& csv);

    /// Load cargos from CSV file. Returns unique_ptr<ICargo>.
    std::vector<std::unique_ptr<ICargo>> loadCargos(const std::string& filepath) const;

    /// Save current cargo state to CSV. Accepts raw pointers (non‑owning).
    void saveCargos(const std::string& filepath,
        const std::vector<ICargo*>& cargos) const;

private:
    FileManager& fileManager_;
    CsvParser& parser_;
};

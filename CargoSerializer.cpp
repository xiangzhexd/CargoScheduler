#include "CargoSerializer.h"
#include "FileManager.h"
#include "CsvParser.h"
#include "CargoFactory.h"

CargoSerializer::CargoSerializer(FileManager& fileMgr, CsvParser& csv)
    : fileManager_(fileMgr), parser_(csv)
{
}

std::vector<std::unique_ptr<ICargo>>
CargoSerializer::loadCargos(const std::string& filepath) const {
    auto lines = fileManager_.loadLines(filepath);
    auto rows = parser_.parseLines(lines);

    std::vector<std::unique_ptr<ICargo>> cargos;
    cargos.reserve(rows.size());

    for (auto& tokens : rows) {
        if (tokens.size() < 4) continue;
        try {
            std::string typeCode = (tokens.size() >= 5 ? tokens[4] : "");
            if (auto ptr = CargoFactory::create(typeCode, tokens)) {
                cargos.push_back(std::move(ptr));
            }
        }
        catch (...) {
            // skip bad rows
        }
    }
    return cargos;
}

void CargoSerializer::saveCargos(const std::string& filepath,
    const std::vector<ICargo*>& cargos) const
{
    // 1) Load the current file (empty vector if nothing yet)
    std::vector<std::string> merged = fileManager_.loadLines(filepath);

    // 2) Append new rows
    merged.reserve(merged.size() + cargos.size());
    for (auto* c : cargos) {
        std::string row =
            c->getCargoId() + ',' +
            c->getCargoDeliverLocation() + ',' +
            c->getCargoDeliverTime() + ',' +
            std::to_string(c->getCargoUnit()) +
            c->toCSVExtra();
        merged.push_back(row);
    }

    // 3) Write back once
    fileManager_.saveLines(filepath, merged);   // overwrites with full list
}

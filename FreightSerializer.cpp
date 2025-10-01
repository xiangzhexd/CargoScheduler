#include "FreightSerializer.h"
#include "FileManager.h"
#include "CsvParser.h"
#include "FreightFactory.h"

FreightSerializer::FreightSerializer(FileManager& fileMgr, CsvParser& csv)
    : fileManager_(fileMgr), parser_(csv)
{
}

std::vector<std::unique_ptr<IFreight>>
FreightSerializer::loadFreights(const std::string& filepath) const {
    auto lines = fileManager_.loadLines(filepath);
    auto rows = parser_.parseLines(lines);

    std::vector<std::unique_ptr<IFreight>> freights;
    freights.reserve(rows.size());

    for (auto& tokens : rows) {
        if (tokens.size() < 4) continue;
        try {
            std::string typeCode = (tokens.size() >= 5 ? tokens[4] : "");
            if (auto ptr = FreightFactory::create(typeCode, tokens)) {
                freights.push_back(std::move(ptr));
            }
        }
        catch (...) {
            // skip malformed
        }
    }
    return freights;
}

void FreightSerializer::saveFreights(const std::string& filepath,
    const std::vector<IFreight*>& freights) const
{
    // 1) Load whatever is already on disk (if the file doesn¡¯t exist,
    //    FileManager::loadLines should return an empty vector)
    std::vector<std::string> merged = fileManager_.loadLines(filepath);

    // 2) Append the new rows we want to persist
    merged.reserve(merged.size() + freights.size());
    for (auto* f : freights) {
        std::string row =
            f->getFreightId() + ',' +
            f->getFreightReadyLocation() + ',' +
            f->getFreightRefuelStopTime() + ',' +
            std::to_string(f->getFreightCapacity()) + ',' +
            std::to_string(f->getUsedCapacity()) +
            f->toCSVExtra();
        merged.push_back(row);
    }

    // 3) Overwrite the file once with the combined contents
    fileManager_.saveLines(filepath, merged);   // ios::trunc inside saveLines
}
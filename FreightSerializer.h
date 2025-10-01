#pragma once

#include <string>
#include <vector>
#include <memory>
#include "IFreight.h"

class FileManager;
class CsvParser;

class FreightSerializer {
public:
    explicit FreightSerializer(FileManager& fileMgr, CsvParser& csv);

    /// Load freights from CSV file. Returns unique_ptr<IFreight> for polymorphism.
    std::vector<std::unique_ptr<IFreight>> loadFreights(const std::string& filepath) const;

    /// Save current freight state to CSV. Accepts raw pointers (non©\owning).
    void saveFreights(const std::string& filepath,
        const std::vector<IFreight*>& freights) const;

private:
    FileManager& fileManager_;
    CsvParser& parser_;
};
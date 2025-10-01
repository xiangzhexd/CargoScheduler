#pragma once

#include "ICargo.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class CargoFactory {
public:
    using CreatorFunc = std::function<std::unique_ptr<ICargo>(const std::vector<std::string>& tokens)>;

    static std::unique_ptr<ICargo> create(const std::string& typeCode, const std::vector<std::string>& tokens);
    static void registerType(const std::string& typeCode, CreatorFunc creator);

private:
    static std::map<std::string, CreatorFunc>& registry();
};

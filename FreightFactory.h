#pragma once

#include "IFreight.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class FreightFactory {
public:
    using CreatorFunc = std::function<std::unique_ptr<IFreight>(const std::vector<std::string>& tokens)>;

    static std::unique_ptr<IFreight> create(const std::string& typeCode, const std::vector<std::string>& tokens);
    static void registerType(const std::string& typeCode, CreatorFunc creator);

private:
    static std::map<std::string, CreatorFunc>& registry();
};
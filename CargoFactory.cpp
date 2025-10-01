#include "CargoFactory.h"

std::map<std::string, CargoFactory::CreatorFunc>& CargoFactory::registry() {
    static std::map<std::string, CreatorFunc> instance;
    return instance;
}

void CargoFactory::registerType(const std::string& typeCode, CreatorFunc creator) {
    registry()[typeCode] = std::move(creator);
}

std::unique_ptr<ICargo> CargoFactory::create(const std::string& typeCode, const std::vector<std::string>& tokens) {
    auto it = registry().find(typeCode);
    if (it != registry().end()) {
        return it->second(tokens);
    }
    return nullptr;
}

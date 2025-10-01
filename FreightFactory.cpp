#include "FreightFactory.h"


std::map<std::string, FreightFactory::CreatorFunc>& FreightFactory::registry() {
    static std::map<std::string, CreatorFunc> instance;
    return instance;
}

void FreightFactory::registerType(const std::string& typeCode, CreatorFunc creator) {
    registry()[typeCode] = std::move(creator);
}

std::unique_ptr<IFreight> FreightFactory::create(const std::string& typeCode, const std::vector<std::string>& tokens) {
    auto it = registry().find(typeCode);
    if (it != registry().end()) {
        return it->second(tokens);
    }
    return nullptr;
}
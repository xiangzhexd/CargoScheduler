#include "FreightStorage.h"
#include <stdexcept>
#include <algorithm>

std::vector<std::shared_ptr<IFreight>> FreightStorage::listAll() const {
    return freights_;  // copy
}

std::shared_ptr<IFreight> FreightStorage::getById(const std::string& id) const {
    for (auto& sp : freights_) {
        if (sp->getFreightId() == id) return sp;
    }
    return nullptr;
}

void FreightStorage::add(std::shared_ptr<IFreight> freight) {
    if (!freight) throw std::invalid_argument("Null freight");
    if (getById(freight->getFreightId()))
        throw std::runtime_error("Duplicate freight ID");
    freights_.push_back(std::move(freight));
}

bool FreightStorage::update(const std::string& id, std::shared_ptr<IFreight> updated) {
    if (!updated) throw std::invalid_argument("Null freight");
    for (auto& sp : freights_) {
        if (sp->getFreightId() == id) {
            if (updated->getFreightId() != id && getById(updated->getFreightId()))
                throw std::runtime_error("Duplicate freight ID");
            sp = std::move(updated);
            return true;
        }
    }
    return false;
}

bool FreightStorage::remove(const std::string& id) {
    auto it = std::remove_if(freights_.begin(), freights_.end(),
        [&](auto& sp) { return sp->getFreightId() == id; });
    if (it == freights_.end()) return false;
    freights_.erase(it, freights_.end());
    return true;
}

void FreightStorage::load(std::vector<std::shared_ptr<IFreight>> freights) {
    freights_ = std::move(freights);
}

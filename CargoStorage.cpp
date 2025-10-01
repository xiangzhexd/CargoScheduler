#include "CargoStorage.h"
#include <stdexcept>
#include <algorithm>

std::vector<std::shared_ptr<ICargo>> CargoStorage::listAll() const {
    return cargos_;  // copy of vector<shared_ptr<ICargo>>
}

std::shared_ptr<ICargo> CargoStorage::getById(const std::string& id) const {
    for (auto& sp : cargos_) {
        if (sp->getCargoId() == id) return sp;
    }
    return nullptr;
}

void CargoStorage::add(std::shared_ptr<ICargo> cargo) {
    if (!cargo) throw std::invalid_argument("Null cargo");
    if (getById(cargo->getCargoId()))
        throw std::runtime_error("Duplicate cargo ID");
    cargos_.push_back(std::move(cargo));
}

bool CargoStorage::update(const std::string& id, std::shared_ptr<ICargo> updated) {
    if (!updated) throw std::invalid_argument("Null cargo");
    for (auto& sp : cargos_) {
        if (sp->getCargoId() == id) {
            if (updated->getCargoId() != id && getById(updated->getCargoId()))
                throw std::runtime_error("Duplicate cargo ID");
            sp = std::move(updated);
            return true;
        }
    }
    return false;
}

bool CargoStorage::remove(const std::string& id) {
    auto it = std::remove_if(cargos_.begin(), cargos_.end(),
        [&](auto& sp) { return sp->getCargoId() == id; });
    if (it == cargos_.end()) return false;
    cargos_.erase(it, cargos_.end());
    return true;
}

void CargoStorage::load(std::vector<std::shared_ptr<ICargo>> cargos) {
    cargos_ = std::move(cargos);
}

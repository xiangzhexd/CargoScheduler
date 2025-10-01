#pragma once

#include "ICargoStore.h"
#include "ICargo.h"
#include <vector>
#include <string>
#include <memory>

class CargoStorage : public ICargoStore {
public:
    CargoStorage() = default;
    ~CargoStorage() override = default;

    // ICargoStore:
    std::vector<std::shared_ptr<ICargo>> listAll() const override;
    std::shared_ptr<ICargo>             getById(const std::string& id) const override;

    void   add(std::shared_ptr<ICargo> cargo) override;
    bool   update(const std::string& id, std::shared_ptr<ICargo> updated) override;
    bool   remove(const std::string& id) override;

    /// Replace entire contents (for bulk loader)
    void load(std::vector<std::shared_ptr<ICargo>> cargos);

private:
    std::vector<std::shared_ptr<ICargo>> cargos_;
};

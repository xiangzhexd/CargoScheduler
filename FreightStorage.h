#pragma once

#include "IFreightStore.h"
#include "IFreight.h"
#include <vector>
#include <string>
#include <memory>

class FreightStorage : public IFreightStore {
public:
    FreightStorage() = default;
    ~FreightStorage() override = default;

    // IFreightStore:
    std::vector<std::shared_ptr<IFreight>> listAll() const override;
    std::shared_ptr<IFreight>             getById(const std::string& id) const override;

    void add(std::shared_ptr<IFreight> freight) override;
    bool update(const std::string& id, std::shared_ptr<IFreight> updated) override;
    bool remove(const std::string& id) override;

    /// Replace entire contents (for bulk loader)
    void load(std::vector<std::shared_ptr<IFreight>> freights);

private:
    std::vector<std::shared_ptr<IFreight>> freights_;
};

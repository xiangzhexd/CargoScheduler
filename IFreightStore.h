#pragma once

#include "IFreight.h"
#include <memory>
#include <string>
#include <vector>

/// All in one interface for freight persistence & lookup
class IFreightStore {
public:
    virtual ~IFreightStore() = default;

    // --- Query operations ---
    virtual std::vector<std::shared_ptr<IFreight>> listAll() const = 0;
    virtual std::shared_ptr<IFreight> getById(const std::string& id) const = 0;

    // --- Mutation operations ---
    virtual void add(std::shared_ptr<IFreight> freight) = 0;
    virtual bool update(const std::string& id, std::shared_ptr<IFreight> updated) = 0;
    virtual bool remove(const std::string& id) = 0;
};

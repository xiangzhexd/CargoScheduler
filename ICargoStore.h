#pragma once

#include "ICargo.h"
#include <memory>
#include <string>
#include <vector>

/// All in one interface for cargo persistence & lookup
class ICargoStore {
public:
    virtual ~ICargoStore() = default;

    // --- Query operations ---
    /// Return all cargos
    virtual std::vector<std::shared_ptr<ICargo>> listAll() const = 0;

    /// Find a cargo by ID (or nullptr if not found)
    virtual std::shared_ptr<ICargo> getById(const std::string& id) const = 0;

    // --- Mutation operations ---
    /// Add a new cargo (throws on duplicate/null)
    virtual void add(std::shared_ptr<ICargo> cargo) = 0;

    /// Update an existing cargo by ID; returns false if not found
    virtual bool update(const std::string& id, std::shared_ptr<ICargo> updated) = 0;

    /// Remove a cargo by ID; returns false if not found
    virtual bool remove(const std::string& id) = 0;
};

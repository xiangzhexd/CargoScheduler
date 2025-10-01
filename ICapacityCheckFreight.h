#pragma once

/// Defines whether a freight can accept more units
class ICapacityCheckFreight {
public:
    virtual ~ICapacityCheckFreight() = default;

    /// Returns true if this freight has room for `units`
    virtual bool canFitCargo(double units) const = 0;
};
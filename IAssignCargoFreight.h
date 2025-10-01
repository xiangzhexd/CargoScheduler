// IAssignCargoFreight.h
#pragma once
#include "IFreight.h"
#include "ICargo.h"

/// Defines cargo-assignment behavior in terms of the cargo interface only
class IAssignCargoFreight {
public:
    virtual ~IAssignCargoFreight() = default;

    /// Assign the cargo; Freight will use cargo.getCargoUnit() and cargo.getCargoId()
    virtual void addAssignedCargo(const ICargo& cargo) = 0;

    /// Reset all assignments
    virtual void resetAssignments() = 0;
};

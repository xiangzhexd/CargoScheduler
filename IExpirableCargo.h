#pragma once

#include "ICargo.h"

/// Defines expiry check for perishable cargo
class IExpirableCargo {
public:
    virtual ~IExpirableCargo() = default;

    /// Returns true if the cargo is expired at the given time
    virtual bool isExpired(const Timepoint& currentTime) const = 0;
};

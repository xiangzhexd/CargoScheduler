#pragma once

#include "ICargo.h"

/// Defines cargo validation rules
class IValidatableCargo {
public:
    virtual ~IValidatableCargo() = default;

    virtual bool isValidCargoId() const = 0;
    virtual bool isValidCargoLocation() const = 0;
    virtual bool isValidDeliveryTime() const = 0;
    virtual bool isValidUnit() const = 0;

    /// Convenience: all validity checks pass
    virtual bool isValid() const = 0;
};

#pragma once

/// Defines freight validation rules
class IValidatableFreight {
public:
    virtual ~IValidatableFreight() = default;

    virtual bool isValidFreightId() const = 0;
    virtual bool isValidFreightLocation() const = 0;
    virtual bool isValidRefuelTime() const = 0;
    virtual bool isValidCapacity() const = 0;

    /// Convenience: all validations pass
    virtual bool isValid() const = 0;
};

#pragma once

#include "ICargo.h"
#include <string>

/// Defines a CSV-hook for subtype-specific serialization
class ISerializableCargo {
public:
    virtual ~ISerializableCargo() = default;
    /// Returns the ¡°extra¡± CSV fields fragment (e.g. ",H" or ",P,20250720")
    virtual std::string toCSVExtra() const = 0;
};
#pragma once

#include <string>

/// Defines a CSV hook for subtype-specific freight serialization
class ISerializableFreight {
public:
    virtual ~ISerializableFreight() = default;

    /// Returns extra CSV fields (e.g. ",H" or ",R")
    virtual std::string toCSVExtra() const = 0;
};

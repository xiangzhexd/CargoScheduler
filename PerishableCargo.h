// PerishableCargo.h
#pragma once

#include "Cargo.h"
#include "IExpirableCargo.h"

/// Concrete Cargo that expires after a given timepoint
class PerishableCargo : public Cargo, public IExpirableCargo {
public:
    PerishableCargo(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             unit,
        const Timepoint& expiry);

    // IExpirableCargo override
    bool isExpired(const Timepoint& currentTime) const override;

    // ISerializableCargo override
    std::string toCSVExtra() const override;

private:
    Timepoint expiry_;
};

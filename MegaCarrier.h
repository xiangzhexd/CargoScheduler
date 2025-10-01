#pragma once

#include "Freight.h"

/// A heavy‑duty carrier, holds up to 12 cargos
class MegaCarrier : public Freight {
public:
    MegaCarrier(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             usedCapacity = 0.0);
    ~MegaCarrier() override = default;

    std::string toCSVExtra() const override;
};
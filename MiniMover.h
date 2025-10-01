// MiniMover.h
#pragma once

#include "Freight.h"

/// A small freight carrier, holds up to 2 cargos
class MiniMover : public Freight {
public:
    MiniMover(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             usedCapacity = 0.0);
    ~MiniMover() override = default;

    std::string toCSVExtra() const override;
};

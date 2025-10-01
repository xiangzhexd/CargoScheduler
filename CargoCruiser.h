// CargoCruiser.h
#pragma once

#include "Freight.h"

/// A medium carrier, holds up to 6 cargos
class CargoCruiser : public Freight {
public:
    CargoCruiser(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             usedCapacity = 0.0);
    ~CargoCruiser() override = default;

    std::string toCSVExtra() const override;
};

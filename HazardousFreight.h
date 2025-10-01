// HazardousFreight.h  :contentReference[oaicite:4]{index=4}
#pragma once

#include "Freight.h"

class HazardousFreight : public Freight {
public:
    HazardousFreight(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             capacity,
        double             usedCapacity = 0.0);
    ~HazardousFreight() override;

    // CSV hook
    std::string toCSVExtra() const override;
};

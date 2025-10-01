// RefrigeratedFreight.h
#pragma once

#include "Freight.h"

/// Concrete Freight that supports refrigerated cargo
class RefrigeratedFreight : public Freight {
public:
    RefrigeratedFreight(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             capacity,
        double             usedCapacity = 0.0,
        bool               hasRefrigeration = true);
    ~RefrigeratedFreight() override = default;

    // ISerializableFreight override
    std::string toCSVExtra() const override;

    // (Optional) override capacity check if needed
    // bool canFitCargo(double units) const override;

private:
    bool hasRefrigeration_;
};

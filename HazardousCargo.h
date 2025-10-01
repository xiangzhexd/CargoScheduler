// HazardousCargo.h
#pragma once

#include "Cargo.h"

/// Concrete Cargo that is always hazardous and cannot be shared
class HazardousCargo : public Cargo {
public:
    HazardousCargo(const std::string& id,
        Timepoint time,
        const std::string& location,
        double unit,
        bool isHazardous = true);
    ~HazardousCargo() override;

    // ISerializableCargo override
    std::string toCSVExtra() const override;

    // ISharableCargo override
    bool canShareWith(const ICargo& other) const override;

    // IValidatableCargo overrides (delegated to base)
    bool isValidCargoId() const override { return Cargo::isValidCargoId(); }
    bool isValidCargoLocation() const override { return Cargo::isValidCargoLocation(); }
    bool isValidDeliveryTime() const override { return Cargo::isValidDeliveryTime(); }
    bool isValidUnit() const override { return Cargo::isValidUnit(); }
    bool isValid() const override { return Cargo::isValid(); }
};

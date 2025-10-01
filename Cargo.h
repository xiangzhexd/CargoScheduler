#pragma once

#include <string>
#include <vector>
#include "ICargo.h"
#include "ISharableCargo.h"
#include "ISerializableCargo.h"
#include "IValidatableCargo.h"

/// Base concrete Cargo: core data + all behavior hooks
class Cargo
    : public ICargo
    , public ISharableCargo
    , public ISerializableCargo
    , public IValidatableCargo
{
private:
    std::string cargoId;
    std::string cargoType;
    Timepoint   cargoDeliverTime;
    std::string cargoDeliverLocation;
    double      cargoUnit;

public:
    static constexpr double minUnit = 1.0;
    static constexpr double maxUnit = 10.0;

    // Constructor / Destructor
    Cargo(const std::string& id,
        Timepoint time,
        const std::string& location,
        double unit,
        const std::string& type);
    ~Cargo() override;

    // --- ICargo overrides ---
    std::string getCargoId() const override;
    std::string getCargoType() const override;
    Timepoint   getCargoDeliverTime() const override;
    std::string getCargoDeliverLocation() const override;
    double      getCargoUnit() const override;

    // --- ISharableCargo override ---
    /// Base rule: share only when destination matches
    bool canShareWith(const ICargo& other) const override;

    // --- ISerializableCargo override ---
    /// Base class has no extra CSV fields
    std::string toCSVExtra() const override;

    // --- IValidatableCargo overrides ---
    bool isValidCargoId() const override;
    bool isValidCargoLocation() const override;
    bool isValidDeliveryTime() const override;
    bool isValidUnit() const override;
    bool isValid() const override;
};


#pragma once

#include <string>
#include <vector>
#include "IFreight.h"
#include "ICapacityCheckFreight.h"
#include "IAssignCargoFreight.h"
#include "ISerializableFreight.h"
#include "IValidatableFreight.h"


/// Base concrete Freight: core getters + capacity, assignment, CSV & validation
class Freight
    : public IFreight
    , public ICapacityCheckFreight
    , public IAssignCargoFreight
    , public ISerializableFreight
    , public IValidatableFreight
{
private:
    std::string               freightID;
    Timepoint                 freightRefuelStopTime;
    std::string               freightReadyLocation;
    std::vector<std::string>  assignedCargoIds;
    std::string               freightType;
    double                    freightCapacity;
    double                    usedCapacity;

public:
    static constexpr int    MIN_CAPACITY = 1;
    static constexpr int    MAX_CAPACITY = 15;

    // Constructor & Destructor
    Freight(const std::string& id,
        Timepoint          time,
        const std::string& location,
        double             capacity,
        const std::string& type,
        double             used = 0.0);
    ~Freight() override;

    // --- IFreight overrides ---
    std::string              getFreightId() const override;
    Timepoint                getFreightRefuelStopTime() const override;
    std::string              getFreightReadyLocation() const override;
    std::string              getFreightType() const override;
    double                   getFreightCapacity() const override;
    double                   getUsedCapacity() const override;
    std::vector<std::string> getAssignedCargoIds() const override;

    // --- ICapacityCheckFreight override ---
    bool canFitCargo(double units) const override;

    // --- IAssignCargoFreight overrides ---
    void addAssignedCargo(const ICargo& cargo) override;
    void resetAssignments() override;

    // --- ISerializableFreight override ---
    std::string toCSVExtra() const override { return ""; }

    // --- IValidatableFreight overrides ---
    bool isValidFreightId() const override;
    bool isValidFreightLocation() const override;
    bool isValidRefuelTime() const override;
    bool isValidCapacity() const override;
    bool isValid() const override;
};

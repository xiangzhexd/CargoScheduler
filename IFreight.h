///IFreight.h Interface for basic freight
#pragma once

#include <string>
#include <vector>

#include "ICargo.h"
#include "ICapacityCheckFreight.h"
#include "IAssignCargoFreight.h"
#include "ISerializableFreight.h"
#include "IValidatableFreight.h"

/// Timepoint alias, e.g. "HHMM"
using Timepoint = std::string;

/// Core freight interface: getters + capacity check + assignment hooks
class IFreight : public ICapacityCheckFreight
    , public IAssignCargoFreight, public ISerializableFreight, public IValidatableFreight {
public:
    virtual ~IFreight() = default;

    // --- Freight data getters ---
    virtual std::string              getFreightId() const = 0;
    virtual Timepoint                getFreightRefuelStopTime() const = 0;
    virtual std::string              getFreightReadyLocation() const = 0;
    virtual std::string              getFreightType() const = 0;
    virtual double                   getFreightCapacity() const = 0;
    virtual double                   getUsedCapacity() const = 0;
    virtual std::vector<std::string> getAssignedCargoIds() const = 0;

    // --- Capacity‑check (inherited) ---
    virtual bool canFitCargo(double units) const override = 0;

    // --- Assignment hooks (inherited) ---
    virtual void addAssignedCargo(const ICargo& cargo) override = 0;
    virtual void resetAssignments() override = 0;

    // now provided by ISerializableFreight:
    virtual std::string toCSVExtra() const = 0;
};

// ISchedulerLogic.h
#pragma once

#include <vector>
#include <string>
#include <memory>

class IFreight;
class ICargo;
class ICargoStore;

/// Policy interface for scheduling. Depends only on the abstract stores & entities.
class ISchedulerLogic {
public:
    virtual ~ISchedulerLogic() = default;

    /// Prepare any internal state (e.g. grouping) before assignment.
    virtual void initialize(const std::vector<IFreight*>& freights,
        const std::vector<ICargo*>& cargos) = 0;

    /// Can this cargo go on this freight at all?
    virtual bool isCompatible(const ICargo& cargo,
        const IFreight& freight) const = 0;

    /// After some cargos are already assigned to the freight, can we still add this cargo?
    /// We now use ICargoStore to do any lookups needed.
    virtual bool canShareWithAssigned(const ICargo& cargo,
        const IFreight& freight,
        ICargoStore& cargoStore) const = 0;

    /// Among all compatible options, how do we rank them?
    virtual double scoreFit(const ICargo& cargo,
        const IFreight& freight) const = 0;

    /// Any cleanup or final reporting after all assignments are done.
    virtual void finalize() = 0;
};

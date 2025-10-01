#pragma once

#include "ISchedulerLogic.h"
#include "ICargoStore.h"

#include <string>

class ICargo;
class IFreight;

/// Fills each freight to capacity before moving on.
class ConsolidationLogic : public ISchedulerLogic {
public:
    void initialize(const std::vector<IFreight*>& freights,
        const std::vector<ICargo*>& cargos) override;

    bool isCompatible(const ICargo& cargo,
        const IFreight& freight) const override;

    bool canShareWithAssigned(const ICargo& cargo,
        const IFreight& freight,
        ICargoStore& cargoStore) const override;

    double scoreFit(const ICargo& cargo,
        const IFreight& freight) const override;

    void finalize() override;

private:
    int parseTime(const std::string& timeStr) const;
    int minutesEarly(const IFreight& freight,
        const ICargo& cargo) const;
};

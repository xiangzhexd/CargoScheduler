#pragma once

#include "ISchedulerLogic.h"
#include "ICargoStore.h"

#include <string>
#include <vector>
#include <unordered_map>

class ICargo;
class IFreight;

/// Groups cargos by destination, then schedules one per freight.
class DestinationGroupLogic : public ISchedulerLogic {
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
    static constexpr std::size_t MAX_GROUP_SIZE = 10;
    static constexpr int          MAX_EARLY_MINUTES = 15;

    // Maps destination ¡ú list of cargo IDs we will attempt to group
    std::unordered_map<std::string, std::vector<std::string>> cargoGroups_;

    int  parseTime(const std::string& hhmm) const;
    int  minutesEarly(const IFreight& freight,
        const ICargo& cargo) const;
};

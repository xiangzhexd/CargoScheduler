// SchedulerPlanner.h
#pragma once

#include "ISchedulerLogic.h"
#include "IFreightStore.h"
#include "ICargoStore.h"

#include <string>
#include <vector>

/// Drives the scheduling process using the injected stores and strategy.
class SchedulerGenerator {
public:
    /// Now takes the abstract stores instead of concrete Storage classes.
    SchedulerGenerator(IFreightStore& freightStore,
        ICargoStore& cargoStore,
        ISchedulerLogic& logic);

    /// Runs the logic to assign cargos ¡ú freights.
    void generateSchedule();

    /// Returns the assigned cargo IDs for one freight.
    std::vector<std::string>
        getFreightAssignments(const std::string& freightId) const;

private:
    IFreightStore& freightStore_;
    ICargoStore& cargoStore_;
    ISchedulerLogic& logic_;
};

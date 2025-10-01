// SchedulerGenerator.cpp
#include "SchedulerGenerator.h"

#include "IFreightStore.h"
#include "ICargoStore.h"
#include "IFreight.h"
#include "ICargo.h"

#include <limits>
#include <unordered_map>

SchedulerGenerator::SchedulerGenerator(
    IFreightStore& fs,
    ICargoStore& cs,
    ISchedulerLogic& logic)
    : freightStore_(fs),
    cargoStore_(cs),
    logic_(logic)
{
}

void SchedulerGenerator::generateSchedule() {
    // 1) Fetch all entities via the store interface
    auto freightSPs = freightStore_.listAll();  // vector<shared_ptr<IFreight>>
    auto cargoSPs = cargoStore_.listAll();    // vector<shared_ptr<ICargo>>

    // Convert to raw-pointer lists for the strategy
    std::vector<IFreight*> freights;
    freights.reserve(freightSPs.size());
    for (auto& sp : freightSPs) freights.push_back(sp.get());

    std::vector<ICargo*> cargos;
    cargos.reserve(cargoSPs.size());
    for (auto& sp : cargoSPs) cargos.push_back(sp.get());

    // 2) Initialize strategy
    logic_.initialize(freights, cargos);

    // 3) Reset previous assignments
    for (auto* f : freights) {
        f->resetAssignments();
    }

    // 4) Track which cargos get assigned
    std::unordered_map<std::string, bool> assigned;
    for (auto* c : cargos) assigned[c->getCargoId()] = false;

    // 5) Strategy‑driven assignment loop
    for (auto* f : freights) {
        double bestScore = -std::numeric_limits<double>::infinity();
        ICargo* bestCargo = nullptr;

        for (auto* c : cargos) {
            if (assigned[c->getCargoId()]) continue;
            if (!logic_.isCompatible(*c, *f)) continue;
            if (!logic_.canShareWithAssigned(*c, *f, cargoStore_)) continue;

            double score = logic_.scoreFit(*c, *f);
            if (score > bestScore) {
                bestScore = score;
                bestCargo = c;
            }
        }

        if (bestCargo) {
            f->addAssignedCargo(*bestCargo);
            assigned[bestCargo->getCargoId()] = true;
        }
    }

    // 6) Finalize
    logic_.finalize();
}

std::vector<std::string>
SchedulerGenerator::getFreightAssignments(const std::string& freightId) const {
    // listAll()/getById() from IFreightStore
    auto fptr = freightStore_.getById(freightId);
    if (fptr) {
        return fptr->getAssignedCargoIds();
    }
    return {};
}

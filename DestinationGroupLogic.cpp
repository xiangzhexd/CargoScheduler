#include "DestinationGroupLogic.h"
#include "ICargo.h"
#include "IFreight.h"
#include "ICargoStore.h"

#include <sstream>
#include <iomanip>
#include <cmath>

void DestinationGroupLogic::initialize(
    const std::vector<IFreight*>& /*freights*/,
    const std::vector<ICargo*>& cargos)
{
    cargoGroups_.clear();
    for (auto* c : cargos) {
        auto& group = cargoGroups_[c->getCargoDeliverLocation()];
        if (group.size() < MAX_GROUP_SIZE)
            group.push_back(c->getCargoId());
    }
}

bool DestinationGroupLogic::isCompatible(
    const ICargo& cargo,
    const IFreight& freight) const
{
    if (cargo.getCargoDeliverLocation() != freight.getFreightReadyLocation())
        return false;
    int early = minutesEarly(freight, cargo);
    if (early < 0 || early > MAX_EARLY_MINUTES)
        return false;
    return freight.canFitCargo(cargo.getCargoUnit());
}

bool DestinationGroupLogic::canShareWithAssigned(
    const ICargo& cargo,
    const IFreight& freight,
    ICargoStore& cargoStore) const
{
    for (auto const& cid : freight.getAssignedCargoIds()) {
        auto sp = cargoStore.getById(cid);
        if (sp) {
            if (!cargo.canShareWith(*sp) || !sp->canShareWith(cargo))
                return false;
        }
    }
    return true;
}

double DestinationGroupLogic::scoreFit(
    const ICargo& cargo,
    const IFreight& freight) const
{
    int early = minutesEarly(freight, cargo);
    if (early < 0)
        return -std::abs(early) * 10.0;
    return 100.0 - static_cast<double>(early);
}

void DestinationGroupLogic::finalize() {
    // optional logging/cleanup
}

int DestinationGroupLogic::parseTime(const std::string& hhmm) const {
    int h = 0, m = 0;
    char sep = (hhmm.size() == 5 ? hhmm[2] : '\0');
    std::istringstream iss(hhmm);
    if (sep == ':')
        iss >> h >> sep >> m;
    else
        iss >> std::setw(2) >> h >> std::setw(2) >> m;
    return h * 60 + m;
}

int DestinationGroupLogic::minutesEarly(
    const IFreight& freight,
    const ICargo& cargo) const
{
    int arr = parseTime(freight.getFreightRefuelStopTime());
    int due = parseTime(cargo.getCargoDeliverTime());
    return due - arr;
}

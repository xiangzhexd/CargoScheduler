#include "ConsolidationLogic.h"
#include "ICargo.h"
#include "IFreight.h"
#include "ICargoStore.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

void ConsolidationLogic::initialize(
    const std::vector<IFreight*>& /*freights*/,
    const std::vector<ICargo*>&   /*cargos*/)
{
    // no per-run setup
}

bool ConsolidationLogic::isCompatible(
    const ICargo& cargo,
    const IFreight& freight) const
{
    if (cargo.getCargoType() == "Hazardous" && freight.getFreightType() != "Hazardous")
        return false;
    if (cargo.getCargoType() == "Perishable" && freight.getFreightType() != "Refrigerated")
        return false;
    if (cargo.getCargoDeliverLocation() != freight.getFreightReadyLocation())
        return false;
    if (minutesEarly(freight, cargo) < 0)
        return false;
    return freight.canFitCargo(cargo.getCargoUnit());
}

bool ConsolidationLogic::canShareWithAssigned(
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

double ConsolidationLogic::scoreFit(
    const ICargo& cargo,
    const IFreight& freight) const
{
    // maximize current usage
    return freight.getUsedCapacity() * 10.0 + freight.getFreightCapacity();
}

void ConsolidationLogic::finalize() {
    // no cleanup needed
}

int ConsolidationLogic::parseTime(const std::string& timeStr) const {
    std::string lower = timeStr;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return std::tolower(c); });
    bool pm = (lower.find("pm") != std::string::npos);
    // strip non-digit
    std::string num;
    for (char c : lower) if (std::isdigit((unsigned char)c) || c == ':') num.push_back(c);
    int h = 0, m = 0;
    if (num.find(':') != std::string::npos) {
        sscanf_s(num.c_str(), "%d:%d", &h, &m);
    }
    else if (num.size() >= 3) {
        h = std::stoi(num.substr(0, num.size() - 2));
        m = std::stoi(num.substr(num.size() - 2));
    }
    if (pm && h < 12) h += 12;
    return h * 60 + m;
}

int ConsolidationLogic::minutesEarly(
    const IFreight& freight,
    const ICargo& cargo) const
{
    int arr = parseTime(freight.getFreightRefuelStopTime());
    int due = parseTime(cargo.getCargoDeliverTime());
    return due - arr;
}

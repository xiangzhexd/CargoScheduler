#include "HazardousCargo.h"

HazardousCargo::HazardousCargo(const std::string& id,
    Timepoint time,
    const std::string& location,
    double unit,
    bool /*isHazardous*/)
    : Cargo(id, time, location, unit, "Hazardous")
{
    // If you ever need to store `isHazardous`, add a member and assign here
}

HazardousCargo::~HazardousCargo() = default;

bool HazardousCargo::canShareWith(const ICargo& /*other*/) const {
    return false;
}

std::string HazardousCargo::toCSVExtra() const {
    return ",H";
}

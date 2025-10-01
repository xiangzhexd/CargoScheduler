// HazardousFreight.cpp  :contentReference[oaicite:5]{index=5}
#include "HazardousFreight.h"

HazardousFreight::HazardousFreight(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             capacity,
    double             usedCapacity)
    : Freight(id, time, location, capacity, "Hazardous", usedCapacity)
{
}

HazardousFreight::~HazardousFreight() = default;

std::string HazardousFreight::toCSVExtra() const {
    return ",H";
}

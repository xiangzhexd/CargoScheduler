// MegaCarrier.cpp
#include "MegaCarrier.h"

MegaCarrier::MegaCarrier(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             usedCapacity)
    : Freight(id,
        time,
        location,
        12.0,           // max capacity
        "MegaCarrier",  // type name
        usedCapacity)
{
}


std::string MegaCarrier::toCSVExtra() const {
    // produces ",MC"
    return ",MC";
}
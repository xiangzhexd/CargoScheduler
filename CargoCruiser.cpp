// CargoCruiser.cpp
#include "CargoCruiser.h"

CargoCruiser::CargoCruiser(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             usedCapacity)
    : Freight(id,
        time,
        location,
        6.0,             // max capacity
        "CargoCruiser",  // type name
        usedCapacity)
{
}


std::string CargoCruiser::toCSVExtra() const {
    // produces ",CC"
    return ",CC";
}
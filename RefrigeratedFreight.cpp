// RefrigeratedFreight.cpp
#include "RefrigeratedFreight.h"

RefrigeratedFreight::RefrigeratedFreight(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             capacity,
    double             usedCapacity,
    bool               hasRefrigeration)
    : Freight(id, time, location, capacity, "Refrigerated", usedCapacity),
    hasRefrigeration_(hasRefrigeration)
{
}

std::string RefrigeratedFreight::toCSVExtra() const {
    // CSV field: ,R
    return ",R";
}

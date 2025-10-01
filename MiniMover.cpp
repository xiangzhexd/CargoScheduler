// MiniMover.cpp
#include "MiniMover.h"

MiniMover::MiniMover(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             usedCapacity)
    : Freight(id,
        time,
        location,
        2.0,            // max capacity
        "MiniMover",    // type name
        usedCapacity)
{
}

std::string MiniMover::toCSVExtra() const {
    return ",MM";
}

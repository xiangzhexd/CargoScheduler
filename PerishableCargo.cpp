// PerishableCargo.cpp
#include "PerishableCargo.h"

PerishableCargo::PerishableCargo(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             unit,
    const Timepoint& expiry)
    : Cargo(id, time, location, unit, "Perishable"),
    expiry_(expiry)
{
}

bool PerishableCargo::isExpired(const Timepoint& currentTime) const {
    // Simple lexicographical comparison assuming "YYYY-MM-DD" format
    return currentTime > expiry_;
}

std::string PerishableCargo::toCSVExtra() const {
    // CSV fields: ,P,YYYY-MM-DD
    return ",P," + expiry_;
}
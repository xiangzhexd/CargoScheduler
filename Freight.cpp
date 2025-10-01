#include "Freight.h"
#include <regex>
#include <algorithm>
#include <cctype>

// Constructor
Freight::Freight(const std::string& id,
    Timepoint          time,
    const std::string& location,
    double             capacity,
    const std::string& type,
    double             used)
    : freightID(id),
    freightRefuelStopTime(time),
    freightReadyLocation(location),
    assignedCargoIds(),
    freightType(type),
    freightCapacity(capacity),
    usedCapacity(used)
{
}

// Destructor
Freight::~Freight() = default;

// --- IFreight implementations ---
std::string Freight::getFreightId() const {
    return freightID;
}

Timepoint Freight::getFreightRefuelStopTime() const {
    return freightRefuelStopTime;
}

std::string Freight::getFreightReadyLocation() const {
    return freightReadyLocation;
}

std::string Freight::getFreightType() const {
    return freightType;
}

double Freight::getFreightCapacity() const {
    return freightCapacity;
}

double Freight::getUsedCapacity() const {
    return usedCapacity;
}

std::vector<std::string> Freight::getAssignedCargoIds() const {
    return assignedCargoIds;
}

// --- ICapacityCheckFreight implementation ---
bool Freight::canFitCargo(double units) const {
    return (usedCapacity + units) <= freightCapacity;
}

// --- IAssignCargoFreight implementations ---
void Freight::addAssignedCargo(const ICargo & cargo) {
    assignedCargoIds.push_back(cargo.getCargoId());
    usedCapacity += cargo.getCargoUnit();
}
void Freight::resetAssignments() {
    assignedCargoIds.clear();
    usedCapacity = 0.0;
}

// --- IValidatableFreight implementations ---
bool Freight::isValidFreightId() const {
    static const std::regex idPattern("^[Ff]\\d+$");
    return std::regex_match(freightID, idPattern);
}

bool Freight::isValidFreightLocation() const {
    static const std::vector<std::string> allowed = {
        "london","paris","tokyo","new york","bangkok"
    };
    std::string lower = freightReadyLocation;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return std::find(allowed.begin(), allowed.end(), lower) != allowed.end();
}

bool Freight::isValidRefuelTime() const {
    static const std::regex timePattern("^(?:[01]\\d|2[0-3])[0-5]\\d$");
    return std::regex_match(freightRefuelStopTime, timePattern);
}

bool Freight::isValidCapacity() const {
    return freightCapacity >= MIN_CAPACITY && freightCapacity <= MAX_CAPACITY;
}

bool Freight::isValid() const {
    return isValidFreightId()
        && isValidFreightLocation()
        && isValidRefuelTime()
        && isValidCapacity();
}

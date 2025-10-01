// Cargo.cpp

#include "Cargo.h"

#include <regex>
#include <algorithm>
#include <cctype>

// Constructor
Cargo::Cargo(const std::string& _cargoId,
    Timepoint          _cargoDeliverTime,
    const std::string& _cargoDeliverLocation,
    double             _cargoUnit,
    const std::string& _cargoType)
    : cargoId(_cargoId)
    , cargoDeliverTime(_cargoDeliverTime)
    , cargoDeliverLocation(_cargoDeliverLocation)
    , cargoUnit(_cargoUnit)
    , cargoType(_cargoType)
{
}

// Destructor
Cargo::~Cargo() = default;

// --- ICargo implementations ---
std::string Cargo::getCargoId() const {
    return cargoId;
}

std::string Cargo::getCargoType() const {
    return cargoType;
}

Timepoint Cargo::getCargoDeliverTime() const {
    return cargoDeliverTime;
}

std::string Cargo::getCargoDeliverLocation() const {
    return cargoDeliverLocation;
}

double Cargo::getCargoUnit() const {
    return cargoUnit;
}

// --- ISharableCargo implementation ---
/// Base rule: any two cargos share if and only if they have the same destination.
bool Cargo::canShareWith(const ICargo& other) const {
    return this->cargoDeliverLocation == other.getCargoDeliverLocation();
}

// --- ISerializableCargo implementation ---
/// Base class has no extra CSV marker: produce an empty string.
std::string Cargo::toCSVExtra() const {
    return "";
}

// --- IValidatableCargo implementations ---

bool Cargo::isValidCargoId() const {
    // Must start with 'C' or 'c' followed by one or more digits.
    static const std::regex pat(R"(^[Cc]\d+$)");
    return std::regex_match(cargoId, pat);
}

bool Cargo::isValidCargoLocation() const {
    // Must be one of the known cities (case©\insensitive)
    static const std::vector<std::string> valid = {
        "london", "paris", "tokyo", "new york", "bangkok"
    };
    std::string lower = cargoDeliverLocation;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return std::find(valid.begin(), valid.end(), lower) != valid.end();
}

bool Cargo::isValidDeliveryTime() const {
    // HHMM from 0000 to 2359
    static const std::regex pat(R"(^(?:[01]\d|2[0-3])[0-5]\d$)");
    return std::regex_match(cargoDeliverTime, pat);
}

bool Cargo::isValidUnit() const {
    return cargoUnit >= minUnit && cargoUnit <= maxUnit;
}

bool Cargo::isValid() const {
    return isValidCargoId()
        && isValidCargoLocation()
        && isValidDeliveryTime()
        && isValidUnit();
}

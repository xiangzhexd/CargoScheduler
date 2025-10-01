/// ICargo.h Interface for basic cargo
#pragma once

#include <string>
#include "ISharableCargo.h"
#include "ISerializableCargo.h"
#include "IValidatableCargo.h"


/// Timepoint is still just a string timestamp (e.g. "HHMM")
using Timepoint = std::string;

/// Abstract interface for all Cargo types
class ICargo : public ISharableCargo, public ISerializableCargo, public IValidatableCargo {
public:
    virtual ~ICargo() = default;

    /// Unique identifier (e.g. "C01")
    virtual std::string getCargoId() const = 0;

    /// Cargo subtype (e.g. "Normal", "Hazardous", "Perishable")
    virtual std::string getCargoType() const = 0;

    /// Scheduled delivery time ("HHMM")
    virtual Timepoint getCargoDeliverTime() const = 0;

    /// Destination location (e.g. "London")
    virtual std::string getCargoDeliverLocation() const = 0;

    /// Quantity/size
    virtual double getCargoUnit() const = 0;
    virtual bool canShareWith(const ICargo& other) const = 0;

    // now provided by ISerializableFreight:
    virtual std::string toCSVExtra() const = 0;
};
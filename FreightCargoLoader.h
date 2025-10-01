// FreightCargoLoader.h
#pragma once

#include "IFreightStore.h"
#include "ICargoStore.h"
#include "FreightSerializer.h"
#include "CargoSerializer.h"

#include <string>

class FreightCargoLoader {
public:
    FreightCargoLoader(FreightSerializer& fs, CargoSerializer& cs)
        : freightSer_(fs), cargoSer_(cs) {
    }

    /// Load fresh data, replacing whatever was in the stores
    void loadAll(const std::string& freightPath,
        const std::string& cargoPath,
        IFreightStore& freightStore,
        ICargoStore& cargoStore);

    /// Save whatever is currently in the stores
    void saveAll(const std::string& freightPath,
        const std::string& cargoPath,
        const IFreightStore& freightStore,
        const ICargoStore& cargoStore);

private:
    FreightSerializer& freightSer_;
    CargoSerializer& cargoSer_;
};

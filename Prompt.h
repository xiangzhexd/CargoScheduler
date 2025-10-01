// Prompt.h
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ISchedulerLogic.h"
#include "IFreightStore.h"
#include "ICargoStore.h"

class Freight;
class Cargo;
class FreightCargoLoader;

class Prompt {
public:
    static const std::string defaultFreightFilepath;
    static const std::string defaultCargoFilepath;

    // Main menu
    int showMainMenuAndGetChoice() const;

    // Strategy selection
    std::unique_ptr<ISchedulerLogic> askForSchedulingMethod();

    // CRUD handlers (work against interfaces only)
    void handleFreightCrud(IFreightStore& fs,
        FreightCargoLoader& loader) const;
    void handleCargoCrud(ICargoStore& cs,
        FreightCargoLoader& loader) const;

    // Display
    void displayScheduleResults(const std::vector<IFreight*>& freights,
        const std::vector<ICargo*>& unassigned) const;

private:
    // Helpers
    int askForMenuChoice(int min, int max) const;
    std::string askForFilePath(const std::string& promptMessage) const;
    std::string getIdFromUser(const std::string& entity) const;

    // Now returns interface pointers built by the factories:
    std::shared_ptr<IFreight> askForFreightDetails() const;
    std::shared_ptr<ICargo>   askForCargoDetails()  const;
};

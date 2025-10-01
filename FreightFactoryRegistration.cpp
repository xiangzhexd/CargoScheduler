// FreightFactoryRegistration.cpp
#include "FreightFactory.h"
#include "Freight.h"
#include "HazardousFreight.h"
#include "RefrigeratedFreight.h"
#include "MiniMover.h"
#include "CargoCruiser.h"
#include "MegaCarrier.h"

namespace {
    // Registers all Freight subclasses at startup
    bool registeredFreights = [] {
        // HazardousFreight: id, readyTime, location, capacity, usedCapacity
        FreightFactory::registerType("H", [](const std::vector<std::string>& t) {
            double cap = 0.0, used = 0.0;
            if (t.size() > 3) try { cap = std::stod(t[3]); }
            catch (...) {}
            if (t.size() > 4) try { used = std::stod(t[4]); }
            catch (...) {}
            return std::make_unique<HazardousFreight>(
                /*id*/        (t.size() > 0 ? t[0] : ""),
                /*readyTime*/ (t.size() > 2 ? t[2] : ""),
                /*location*/  (t.size() > 1 ? t[1] : ""),
                /*capacity*/  cap,
                /*usedCap*/   used
            );
            });

        // RefrigeratedFreight: id, readyTime, location, capacity, usedCapacity
        FreightFactory::registerType("R", [](const std::vector<std::string>& t) {
            double cap = 0.0, used = 0.0;
            if (t.size() > 3) try { cap = std::stod(t[3]); }
            catch (...) {}
            if (t.size() > 4) try { used = std::stod(t[4]); }
            catch (...) {}
            return std::make_unique<RefrigeratedFreight>(
                /*id*/             (t.size() > 0 ? t[0] : ""),
                /*readyTime*/      (t.size() > 2 ? t[2] : ""),
                /*location*/       (t.size() > 1 ? t[1] : ""),
                /*capacity*/       cap,
                /*usedCap*/        used,
                /*hasRefrig*/      true
            );
            });

        // MiniMover: id, readyTime, location, usedCapacity only (capacity = 2)
        FreightFactory::registerType("MM", [](const std::vector<std::string>& t) {
            double used = 0.0;
            if (t.size() > 4) try { used = std::stod(t[4]); }
            catch (...) {}
            return std::make_unique<MiniMover>(
                /*id*/        (t.size() > 0 ? t[0] : ""),
                /*readyTime*/ (t.size() > 2 ? t[2] : ""),
                /*location*/  (t.size() > 1 ? t[1] : ""),
                /*usedCap*/   used
            );
            });

        // CargoCruiser: id, readyTime, location, usedCapacity only (capacity = 6)
        FreightFactory::registerType("CC", [](const std::vector<std::string>& t) {
            double used = 0.0;
            if (t.size() > 4) try { used = std::stod(t[4]); }
            catch (...) {}
            return std::make_unique<CargoCruiser>(
                /*id*/        (t.size() > 0 ? t[0] : ""),
                /*readyTime*/ (t.size() > 2 ? t[2] : ""),
                /*location*/  (t.size() > 1 ? t[1] : ""),
                /*usedCap*/   used
            );
            });

        // MegaCarrier: id, readyTime, location, usedCapacity only (capacity = 12)
        FreightFactory::registerType("MC", [](const std::vector<std::string>& t) {
            double used = 0.0;
            if (t.size() > 4) try { used = std::stod(t[4]); }
            catch (...) {}
            return std::make_unique<MegaCarrier>(
                /*id*/        (t.size() > 0 ? t[0] : ""),
                /*readyTime*/ (t.size() > 2 ? t[2] : ""),
                /*location*/  (t.size() > 1 ? t[1] : ""),
                /*usedCap*/   used
            );
            });

        // Default (Standard) Freight: id, readyTime, location, capacity, usedCapacity
        FreightFactory::registerType("", [](const std::vector<std::string>& t) {
            double cap = 0.0, used = 0.0;
            if (t.size() > 3) try { cap = std::stod(t[3]); }
            catch (...) {}
            if (t.size() > 4) try { used = std::stod(t[4]); }
            catch (...) {}
            return std::make_unique<Freight>(
                /*id*/        (t.size() > 0 ? t[0] : ""),
                /*readyTime*/ (t.size() > 2 ? t[2] : ""),
                /*location*/  (t.size() > 1 ? t[1] : ""),
                /*capacity*/  cap,
                /*type*/      "Standard",
                /*usedCap*/   used
            );
            });

        return true;
        }();
}

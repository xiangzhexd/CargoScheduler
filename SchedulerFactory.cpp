#include "SchedulerFactory.h"

const std::map<SchedulerStrategy, SchedulerFactory::CreatorFunc> SchedulerFactory::creators_ = {
    { SchedulerStrategy::DestinationGroup, [] { return std::make_unique<DestinationGroupLogic>(); } },
    { SchedulerStrategy::Consolidation,    [] { return std::make_unique<ConsolidationLogic>(); } },
    // { SchedulerStrategy::TimePriority,    [] { return std::make_unique<TimePriorityLogic>(); } },
    // { SchedulerStrategy::CostOptimized,   [] { return std::make_unique<CostOptimizedLogic>(); } }
};

std::unique_ptr<ISchedulerLogic> SchedulerFactory::create(SchedulerStrategy strategy) {
    auto it = creators_.find(strategy);
    if (it != creators_.end()) {
        return it->second();
    }
    return nullptr;
}

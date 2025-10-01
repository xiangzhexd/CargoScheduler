#pragma once

#include "ISchedulerLogic.h"
#include "DestinationGroupLogic.h"
#include "ConsolidationLogic.h"


#include <memory>
#include <functional>
#include <map>

enum class SchedulerStrategy {
    DestinationGroup,
    Consolidation
};

class SchedulerFactory {
public:
    using CreatorFunc = std::function<std::unique_ptr<ISchedulerLogic>()>;

    static std::unique_ptr<ISchedulerLogic> create(SchedulerStrategy strategy);

private:
    static const std::map<SchedulerStrategy, CreatorFunc> creators_;
};
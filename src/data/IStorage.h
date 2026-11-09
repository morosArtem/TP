#pragma once
#include "../core/TaskManager.h"
#include "../core/FinanceManager.h"

class IStorage {
public:
    virtual ~IStorage() = default;
    virtual bool save(const TaskManager& tm, const FinanceManager& fm) = 0;
    virtual bool load(TaskManager& tm, FinanceManager& fm) = 0;
};
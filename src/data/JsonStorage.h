#pragma once
#include <string>

#include "IStorage.h"


class JsonStorage : public IStorage {
private:
    std::string filepath_;
public:
    explicit JsonStorage(const std::string& filepath);
    bool save(const TaskManager& tm, const FinanceManager& fm) override;
    bool load(TaskManager& tm, FinanceManager& fm) override;
};
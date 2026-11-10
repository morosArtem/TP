#include "JsonStorage.h"
#include <fstream>
#include <nlohmann/json.hpp>

#include "models/Transaction.h"
#include "models/Category.h"
#include "models/Budget.h"
#include "core/TaskManager.h"
#include "core/FinanceManager.h"

using json = nlohmann::json;

JsonStorage::JsonStorage(const std::string& filepath) : filepath_(filepath) {}

bool JsonStorage::save(const TaskManager& tm, const FinanceManager& fm) {
    json j;

    j["categories"] = json::array();
    for (const auto& c : fm.getAllCategories()) {
        j["categories"].push_back({
            {"id", c.id},
            {"name", c.name},
            {"type", c.type}
            });
    }

    j["transactions"] = json::array();
    for (const auto& t : fm.getAllTransaction()) {
        j["transactions"].push_back({
            {"id", t.id},
            {"amount", t.amount},
            {"categoryId", t.categoryId},
            {"date", json::array({t.date.day, t.date.month, t.date.year})},
            {"type", t.type}
            });
    }

    j["budgets"] = json::array();
    for (const auto& b : fm.getAllBudget()) {
        j["budgets"].push_back({
            {"categoryId", b.categoryId},
            {"limit", b.limit},
            {"period", json::array({b.period.day, b.period.month, b.period.year})}
            });
    }

    std::ofstream file(filepath_);
    if (!file.is_open()) {
        return false;
    }
    file << j.dump(4);
    return true;
}

bool JsonStorage::load(TaskManager& tm, FinanceManager& fm) {
    std::ifstream file(filepath_);
    if (!file.is_open()) {
        return false;
    }

    json j;
    try {
        file >> j;
    }
    catch (const json::parse_error& e) {
        return false;
    }

    if (j.contains("categories")) {
        for (const auto& item : j["categories"]) {
            Category c;
            c.id = item["id"];
            c.name = item["name"];
            c.type = item["type"];

        }
    }

    if (j.contains("transactions")) {
        for (const auto& item : j["transactions"]) {
            Transaction t;
            t.id = item["id"];
            t.amount = item["amount"];
            t.categoryId = item["categoryId"];
            t.type = item["type"];

            t.date = { item["date"][0], item["date"][1], item["date"][2] };

        }
    }

    if (j.contains("budgets")) {
        for (const auto& item : j["budgets"]) {
            Budget b;
            b.categoryId = item["categoryId"];
            b.limit = item["limit"];

            b.period = { item["period"][0], item["period"][1], item["period"][2] };

            fm.setBudget(b);
        }
    }

    return true;
}
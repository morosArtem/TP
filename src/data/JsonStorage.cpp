#include "JsonStorage.h"
#include <fstream>
#include <nlohmann/json.hpp>

#include "models/Transaction.h"
#include "models/Category.h"
#include "models/Budget.h"
#include "models/Task.h"
#include "core/TaskManager.h"
#include "core/FinanceManager.h"

using json = nlohmann::json;

JsonStorage::JsonStorage(const std::string& filepath) : filepath_(filepath) {}

bool JsonStorage::save(const TaskManager& tm, const FinanceManager& fm) {
    json j;

    j["tasks"] = json::array();
    for (const auto& t : tm.getAllTask()) {
        j["tasks"].push_back({
            {"id", t.id},
            {"title", t.title},
            {"description", t.description},
            {"deadline", json::array({t.deadline.day, t.deadline.month, t.deadline.year})},
            {"priority", static_cast<int>(t.priority)},
            {"completed", t.completed}
            });
    }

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
    catch (const json::parse_error&) {
        return false;
    }

    if (j.contains("tasks")) {
        for (const auto& item : j["tasks"]) {
            Task t;
            t.id = item["id"];
            t.title = item["title"];
            t.description = item["description"];
            t.priority = static_cast<Priority>(item["priority"].get<int>());
            t.completed = item["completed"];
            t.deadline = { item["deadline"][0], item["deadline"][1], item["deadline"][2] };
            tm.addLoadedTask(t);
        }
    }

    if (j.contains("categories")) {
        for (const auto& item : j["categories"]) {
            Category c;
            c.id = item["id"];
            c.name = item["name"];
            c.type = item["type"];
            fm.addLoadedCategory(c);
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
            fm.addLoadedTransaction(t);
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

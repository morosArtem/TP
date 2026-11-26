#pragma once

#include <optional>
#include <string>
#include <vector>


#include "models/Budget.h"
#include "models/Transaction.h"
#include "models/Category.h"
#include "models/Date.h"

class FinanceManager {
private:
    std::vector<Transaction> transactions_;
    std::vector<Category> categories_;
    std::vector<Budget> budgets_;

    int nextTransactionId = 1;
    int nextCategoryId = 1;

public:
    int addTransaction(const Transaction& transaction);
    bool updateTransaction(const Transaction& transaction);
    bool removeTransaction(int id);

    std::optional<Transaction> getTransaction(int id) const;
    std::vector<Transaction> getAllTransaction() const;
    std::vector<Transaction> getTransactionInRange(const Date& from, const Date& to) const;
    std::vector<Transaction> getTransactionByCategory(int categoryId) const;

    void addLoadedTransaction(const Transaction& t);

    int addCategory(const Category& category);
    bool updateCategory(const Category& category);
    bool removeCategory(int id);

    std::optional<Category> getCategory(int id) const;
    std::vector<Category> getAllCategories() const;
    std::vector<Category> getCategoriesByType(const std::string& type) const;

    void addLoadedCategory(const Category& c);

    void setBudget(const Budget& budget);
    bool removeBudget(int categoryId);

    std::optional<Budget> getBudget(int categoryId) const;
    std::vector<Budget> getAllBudget() const;

    double getBalance() const;
    double getBalanceInRange(const Date& from, const Date& to) const;
    double getTotalByCategory(int categoryId, const Date& from, const Date& to) const;

    double getTotalIncome(const Date& from, const Date& to) const;
    double getTotalExpense(const Date& from, const Date& to) const;

    double getSpentForBudget(int categoryId) const;
    double getBudgetRemaining(int categoryId) const;
};
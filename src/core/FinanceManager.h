#pragma once

#include "Budget.h"
#include "Transaction.h"
#include "Category.h"
#include "Date.h"
#include <optional>
#include <vector>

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
	std::vector<Transaction> getTransactionByCategory(int CategoryId) const;

	void addLoadedTransaction(const Transaction& t);

	int addCategory(const Category& category);
	bool updateCategory(const Category& category);
	bool removeCategory(int id);

	std::optional<Category> getCategory(int id) const;
	std::vector<Category> getAllCategories() const;
	std::vector<Category> getCategoriesByType(std::string type) const;

	void addLoadedCategory(const Category& c);

	void setBudget(const Budget& budget);
	bool removeBudget(int categoryId);

	std::optional<Budget> getBudget(int categoryId) const;
	std::vector<Budget> getAllBudget() const;

	int getBalance() const;
	int getBalanceInRange(const Date& from, const Date& to) const;
	int getTotalByCategory(int categoryId, const Date& from, const Date& to) const;

	int getTotalIncome(const Date& from, const Date& to) const;
	int getTotalExpense(const Date& from, const Date& to) const;

	int getSpentForBudget(int categoryId) const;
	int getBudgetRemaining(int categoryId) const;
};
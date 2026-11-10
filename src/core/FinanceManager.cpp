#include "FinanceManager.h"
#include <stdexcept>
#include <vector>

namespace {
	int dateToInt(const Date& date) {
		return date.year * 10000 + date.month * 100 + date.day; // для срвнения (YYYYMMDD)
	}

	bool inRange(const Date& date, const Date& from, const Date& to) {
		const int validation = dateToInt(date);
		const int low = dateToInt(from);
		const int hight = dateToInt(to);
		return validation >= low && validation <= hight;
	}

	bool sameMonth(const Date& a, const Date& b) {
		return a.year == b.year && a.month ==b.month;
	}

	constexpr const char* kIncome = "income";
	constexpr const char* kExpense = "expense";
}

int FinanceManager::addTransaction(const Transaction& transaction) {
	if (transaction.type != kIncome && transaction.type != kExpense) 
		throw std::invalid_argument("Transaction.type must be 'income' or 'expense'");

	Transaction copy = transaction;
	copy.id = nextTransactionId++;
	transactions_.push_back(copy);
	return copy.id;
}

bool FinanceManager::updateTransaction(const Transaction& transaction) {
	auto it = std::find_if(transactions_.begin(), transactions_.end(),
		[&](const Transaction& x) {return x.id == transaction.id; });
	if (it == transactions_.end())
		return false;
	if (transaction.type != kIncome && transaction.type != kExpense)
		return false;

	*it = transaction;
	return true;
}

bool FinanceManager::removeTransaction(int id) {
	auto it = std::remove_if(transactions_.begin(), transactions_.end(),
		[&](const Transaction& x) { return x.id == id; });
	if (it == transactions_.end()) return false;
	transactions_.erase(it, transactions_.end());
	return true;
}

std::optional<Transaction> FinanceManager::getTransaction(int id) const {
	auto it = std::find_if(transactions_.begin(), transactions_.end(),
		[&](const Transaction& x) {return x.id == id; });
	if (it == transactions_.end())
		return std::nullopt;
	return *it;
}

std::vector<Transaction> FinanceManager::getAllTransaction() const {
	return transactions_;
}

std::vector<Transaction> FinanceManager::getTransactionInRange(const Date& from, const Date& to) const {
	std::vector<Transaction> result;
	for (const auto& transaction : transactions_)
		if (inRange(transaction.date, from, to))
			result.push_back(transaction);
	return result;
}

std::vector<Transaction> FinanceManager::getTransactionByCategory(int categoryId) const {
	std::vector<Transaction> result;
	for (const auto& transaction : transactions_)
		if (transaction.categoryId == categoryId)
			result.push_back(transaction);
	return result;
}

void FinanceManager::addLoadedTransaction(const Transaction& t) {
	transactions_.push_back(t);
	if (t.id >= nextTransactionId) nextTransactionId = t.id + 1;
}

int FinanceManager::addCategory(const Category& category) {
	if (category.type != kIncome && category.type != kExpense)
		throw std::invalid_argument("Category.type must be 'income' or 'expense'");

	Category copy = category;
	copy.id = nextCategoryId++;
	categories_.push_back(copy);
	return copy.id;
}

bool FinanceManager::updateCategory(const Category& category) {
	auto it = std::find_if(categories_.begin(), categories_.end(),
		[&](const Category& x) {return  x.id == category.id; });

	if (it == categories_.end())
		return false;
	if (category.type != kIncome && category.type != kExpense)
		return false;

	*it = category;
	return true;
}

bool FinanceManager::removeCategory(int id) {
	for (const auto& transaction : transactions_)
		if (transaction.categoryId == id)
			return false;
	for (const auto& budget : budgets_)
		if (budget.categoryId == id)
			return false;

	auto it = std::remove_if(categories_.begin(), categories_.end(),
		[&](const Category& x) {return x.id == id; });
	if (it == categories_.end())
		return false;
	categories_.erase(it, categories_.end());
	return true;
}

std::optional<Category> FinanceManager::getCategory(int id) const {
	auto it = std::find_if(categories_.begin(), categories_.end(),
		[&](const Category& x) {return x.id == id; });
	if (it == categories_.end())
		return std::nullopt;
	return *it;
}

std::vector<Category> FinanceManager::getAllCategories() const {
	return categories_;
}

std::vector<Category> FinanceManager::getCategoriesByType(std::string type) const {
	std::vector<Category> result;
	for (const auto& category : categories_)
		if (category.type == type)
			result.push_back(category);
	return result;
}

void FinanceManager::addLoadedCategory(const Category& c) {
	categories_.push_back(c);
	if (c.id >= nextCategoryId) nextCategoryId = c.id + 1;
}

void FinanceManager::setBudget(const Budget& budget) {
	auto it = std::find_if(budgets_.begin(), budgets_.end(),
		[&](const Budget& x) {return x.categoryId == budget.categoryId; });
	if (it == budgets_.end())
		budgets_.push_back(budget);
	else
		*it = budget;
}

bool FinanceManager::removeBudget(int categoryId) {
	auto it = std::remove_if(budgets_.begin(), budgets_.end(),
		[&](const Budget& x) {x.categoryId == categoryId; });
	if (it == budgets_.end())
		return false;
	budgets_.erase(it, budgets_.end());
	return true;
}

std::optional<Budget>FinanceManager::getBudget(int categoryId) const {
	auto it = std::find_if(budgets_.begin(), budgets_.end(),
		[&](const Budget& x) {return x.categoryId == categoryId; });
	if (it == budgets_.end())
		return std::nullopt;
	return *it;
}

std::vector<Budget>FinanceManager::getAllBudget() const {
	return budgets_;
}

int FinanceManager::getBalance() const {
	int balance = 0;
	for (const auto& transaction : transactions_)
		balance += (transaction.type == kIncome) ? transaction.amount : -transaction.amount;
	return balance;
}

int FinanceManager::getBalanceInRange(const Date& from, const Date& to) const {
	int balance = 0;
	for (const auto& transaction : transactions_)
		if (inRange(transaction.date, from, to))
			balance += (transaction.type == kIncome) ? transaction.amount : -transaction.amount;
	return balance;
}

int FinanceManager::getTotalByCategory(int categoryId, const Date& from, const Date& to) const {
	int total = 0;
	for (const auto& transaction : transactions_)
		if (transaction.categoryId == categoryId && inRange(transaction.date, from, to))
			total += transaction.amount;
	return total;
}

int FinanceManager::getTotalIncome(const Date& from, const Date& to) const {
	int total = 0;
	for (const auto& transaction : transactions_)
		if (transaction.type == kIncome && inRange(transaction.date, from, to))
			total += transaction.amount;
	return total;
}

int FinanceManager::getTotalExpense(const Date& from, const Date& to) const {
	int total = 0;
	for (const auto& transaction : transactions_)
		if (transaction.type == kExpense && inRange(transaction.date, from, to))
			total += transaction.amount;
	return total;
}

int FinanceManager::getSpentForBudget(int categoryId) const {
	auto budget = getBudget(categoryId);
	if (!budget)
		return 0;

	const Date from{ 1, budget->period.month, budget->period.year };
	const Date to{ 31, budget->period.month, budget->period.year };

	int spent = 0;
	for (const auto& transaction : transactions_)
		if (transaction.categoryId == categoryId && transaction.type == kExpense && inRange(transaction.date, from, to))
			spent += transaction.amount;
	return spent;
}

int FinanceManager::getBudgetRemaining(int categoryId) const {
	auto budget = getBudget(categoryId);
	if (!budget)
		return 0;
	return budget->limit - getSpentForBudget(categoryId);
}
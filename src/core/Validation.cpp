#include "Validation.h"

namespace Validation {
	std::string validateTaskTitle(const std::string& title) {
		if (title.empty()) return "The task name cannot be empty.";
		if (title.length() > 100) return "The task name is too long (max. 100 characters).";
		return "";
	}

	std::string validateAmount(int amount) {
		if (amount <= 0)return "The amount must be greater than zero.";
		if (amount > 10000000000000000) return "The amount is too large.";
		return "";
	}

	std::string validateDate(const Date& date) {
		if (date.year < 1900 || date.year > 2100) return "Invalid year.";
		if (date.month < 1 || date.month > 12) return "Invalid month.";
		int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		if ((date.year % 4 == 0 && date.year % 100 != 0) || (date.year % 400 == 0)) {
			daysInMonth[2] = 29;
		}
		if (date.day<1 || date.day>daysInMonth[date.month]) {
			return "Invalid day for the specified month.";
		}
		return "";
	}

	std::string validateCategoryName(const std::string& name) {
		if (name.empty())return "The category name cannot be empty.";
		return "";
	}
}
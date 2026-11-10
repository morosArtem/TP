#pragma once

#include <string>
#include "models/Date.h"

namespace Validation {
	std::string validateTaskTitle(const std::string& title);
	std::string validateAmount(int amount);
	std::string validateDate(const Date& date);
	std::string validateCategoryName(const std::string& name);
}
#pragma once

#include <string>
#include "models/Date.h"

namespace Validation {
    std::string validateTaskTitle(const std::string& title);
    std::string validateAmount(double amount);
    std::string validateDate(const Date& date);
    std::string validateCategoryName(const std::string& name);
}

#pragma once
#include <iomanip>
#include <sstream>
#include <string>
#include "models/Date.h"

namespace Format {
    // Форматирование денег: 1500.5 -> "1500.50 руб."
    inline std::string FormatMoney(double amount) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << amount << " руб.";
        return oss.str();
    }

    // Форматирование даты: {5, 11, 2026} -> "05.11.2026"
    inline std::string FormatDate(const Date& date) {
        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(2) << date.day << "."
            << std::setw(2) << date.month << "."
            << std::setw(4) << date.year;
        return oss.str();
    }
}
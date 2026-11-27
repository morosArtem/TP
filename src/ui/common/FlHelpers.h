#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include "models/Date.h"

// ============================================================
// 1. Форматирование даты для вывода: {5, 11, 2026} -> "05.11.2026"
// ============================================================
inline std::string dateToString(const Date& d) {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << d.day << "."
        << std::setw(2) << d.month << "."
        << std::setw(4) << d.year;
    return oss.str();
}

// ============================================================
// 2. Парсинг даты из Fl_Input: "05.11.2026" -> {5, 11, 2026}
//    При ошибке — дефолт {1, 1, 2020}.
//    ⚠️ Проверка корректности (день 1–31, месяц 1–12) —
//    ответственность Validation::validateDate, не этой функции.
// ============================================================
inline Date stringToDate(const std::string& str) {
    Date d{ 1, 1, 2020 };
    char dot1, dot2;
    std::istringstream iss(str);
    if (iss >> d.day >> dot1 >> d.month >> dot2 >> d.year) {
        if (dot1 != '.' || dot2 != '.') return { 1, 1, 2020 };
    } else {
        return { 1, 1, 2020 };
    }
    return d;
}

// ============================================================
// 3. Форматирование денег: 1500.5 -> "1500.50 руб."
// ============================================================
inline std::string formatMoney(double amount) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount << " руб.";
    return oss.str();
}

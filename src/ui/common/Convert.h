#pragma once
#include <string>
#include <sstream>
#include "models/Date.h"

// ⚠️ ВНИМАНИЕ: этот файл дублирует функциональность FlHelpers.h
// (stringToDate) и Format.h. Рекомендую удалить Convert.h,
// оставив один общий хелпер (например, FlHelpers.h).
namespace Convert {
    // Преобразование строки "ДД.ММ.ГГГГ" в структуру Date.
    // При ошибке формата возвращает {1, 1, 2020} — «безопасный» дефолт.
    inline Date StringToDate(const std::string& str) {
        Date d{ 1, 1, 2020 };
        char dot1, dot2;
        std::istringstream iss(str);
        if (iss >> d.day >> dot1 >> d.month >> dot2 >> d.year) {
            if (dot1 != '.' || dot2 != '.') {
                return { 1, 1, 2020 };   // неверный разделитель
            }
        }
        return d;
    }
}

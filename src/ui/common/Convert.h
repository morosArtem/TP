#pragma once

#include <string>
#include <sstream>
#include "models/Date.h"

namespace Convert {
    // Преобразование строки (например, из Fl_Input) в структуру Date
    inline Date StringToDate(const std::string& str) {
        Date d{ 1, 1, 2020 }; // Значение по умолчанию
        char dot1, dot2;
        std::istringstream iss(str);
        if (iss >> d.day >> dot1 >> d.month >> dot2 >> d.year) {
            if (dot1 != '.' || dot2 != '.') {
                return { 1, 1, 2020 }; // Ошибка формата
            }
        }
        return d;
    }
}
#pragma once

#include <wx/string.h>
#include "models/Date.h"
#include "ui/common/Convert.h"
#include <iomanip>
#include <sstream>

namespace Format {
    inline wxString FormatMoney(double amount, const wxString& prefix = "") {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << amount;
        return prefix + Convert::ToWx(oss.str()) + " руб.";
    }
    inline wxString FormatDate(const Date& date) {
        return wxString::Format("%02d.%02d.%04d", date.day, date.month, date.year);
    }
}

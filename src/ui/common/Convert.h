#pragma once

#include <wx/string.h>
#include <wx/datetime.h>
#include "models/Date.h"
#include <string>

namespace Convert {
    inline wxString ToWx(const std::string& str) { return wxString::FromUTF8(str.c_str()); }
    inline std::string ToStd(const wxString& str) { return std::string(str.ToUTF8()); }

    inline Date ToDate(const wxDateTime& dt) {
        return Date{ dt.GetDay(), static_cast<int>(dt.GetMonth()) + 1, dt.GetYear() };
    }
    inline wxDateTime ToWxDate(const Date& d) {
        return wxDateTime(d.day, static_cast<wxDateTime::Month>(d.month - 1), d.year);
    }
}

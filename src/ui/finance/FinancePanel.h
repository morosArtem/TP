#pragma once

#include <wx/wx.h>
#include <wx/listctrl.h>
#include "core/FinanceManager.h"

class FinancePanel : public wxPanel {
public:
    FinancePanel(wxWindow* parent, FinanceManager& manager);
    void RefreshData();

private:
    void OnAdd(wxCommandEvent& event);
    void OnDelete(wxCommandEvent& event);

    FinanceManager& manager_;
    wxListCtrl* list_;
    wxStaticText* balanceLabel_;
};
#pragma once

#include <wx/wx.h>
#include <wx/listctrl.h>
#include "core/FinanceManager.h"

class BudgetPanel : public wxPanel {
public:
    BudgetPanel(wxWindow* parent, FinanceManager& manager);
    void RefreshData();

private:
    void OnAdd(wxCommandEvent& event);
    void OnEdit(wxCommandEvent& event);
    void OnDelete(wxCommandEvent& event);

    FinanceManager& manager_;
    wxListCtrl* list_;
};

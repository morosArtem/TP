#pragma once

#include <wx/wx.h>
#include <wx/spinctrl.h>
#include "core/FinanceManager.h"

class BudgetDialog : public wxDialog {
public:
    BudgetDialog(wxWindow* parent, FinanceManager& manager, const Budget& budget = Budget{ 0, 0, Date{ 1, 1, 2026 } });
    Budget GetBudget() const;

private:
    void OnOk(wxCommandEvent& event);

    FinanceManager& manager_;
    wxChoice* categoryChoice_;
    wxSpinCtrlDouble* limitCtrl_;
    wxSpinCtrl* monthCtrl_;
    wxSpinCtrl* yearCtrl_;

    Budget result_;
};

#pragma once

#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <wx/datectrl.h>
#include "core/FinanceManager.h"

class TransactionDialog : public wxDialog {
public:
    TransactionDialog(wxWindow* parent, FinanceManager& manager);
    Transaction GetTransaction() const;

private:
    void OnOk(wxCommandEvent& event);
    void PopulateCategories();

    FinanceManager& manager_;
    wxSpinCtrlDouble* amountCtrl_;
    wxChoice* categoryChoice_;
    wxRadioBox* typeRadio_;
    wxDatePickerCtrl* dateCtrl_;

    Transaction result_;
};

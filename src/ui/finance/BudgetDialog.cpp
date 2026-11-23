#include "BudgetDialog.h"
#include "ui/common/Convert.h"
#include "core/Validation.h"

BudgetDialog::BudgetDialog(wxWindow* parent, FinanceManager& manager, const Budget& budget)
    : wxDialog(parent, wxID_ANY, "Бюджет", wxDefaultPosition, wxSize(320, 380)),
      manager_(manager), result_(budget)
{
    auto* sizer = new wxBoxSizer(wxVERTICAL);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Категория (расход):"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    categoryChoice_ = new wxChoice(this, wxID_ANY);
    sizer->Add(categoryChoice_, 0, wxEXPAND | wxALL, 10);

    auto categories = manager_.getCategoriesByType("expense");
    int selectedIdx = wxNOT_FOUND;
    for (int i = 0; i < static_cast<int>(categories.size()); ++i) {
        categoryChoice_->Append(Convert::ToWx(categories[i].name),
            new wxStringClientData(std::to_string(categories[i].id)));
        if (categories[i].id == result_.categoryId)
            selectedIdx = i;
    }
    if (selectedIdx != wxNOT_FOUND)
        categoryChoice_->SetSelection(selectedIdx);
    else if (categoryChoice_->GetCount() > 0)
        categoryChoice_->SetSelection(0);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Лимит:"), 0, wxLEFT | wxRIGHT, 10);
    limitCtrl_ = new wxSpinCtrlDouble(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
        wxSP_ARROW_KEYS, 0, 1e15, result_.limit > 0 ? result_.limit : 1000, 0.01);
    sizer->Add(limitCtrl_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Период (месяц / год):"), 0, wxLEFT | wxRIGHT, 10);
    auto* periodSizer = new wxBoxSizer(wxHORIZONTAL);
    monthCtrl_ = new wxSpinCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
        wxSP_ARROW_KEYS, 1, 12, result_.period.month);
    yearCtrl_ = new wxSpinCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
        wxSP_ARROW_KEYS, 1900, 2100, result_.period.year);
    periodSizer->Add(monthCtrl_, 1, wxRIGHT, 5);
    periodSizer->Add(yearCtrl_, 1);
    sizer->Add(periodSizer, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

    auto* btnSizer = CreateStdDialogButtonSizer(wxOK | wxCANCEL);
    sizer->Add(btnSizer, 0, wxEXPAND | wxALL, 10);

    Bind(wxEVT_BUTTON, &BudgetDialog::OnOk, this, wxID_OK);
    SetSizerAndFit(sizer);
}

void BudgetDialog::OnOk(wxCommandEvent&) {
    if (categoryChoice_->GetSelection() == wxNOT_FOUND) {
        wxMessageBox("Выберите категорию!", "Ошибка", wxOK | wxICON_ERROR);
        return;
    }

    result_.limit = limitCtrl_->GetValue();

    std::string amountErr = Validation::validateAmount(result_.limit);
    if (!amountErr.empty()) {
        wxMessageBox(Convert::ToWx(amountErr), "Ошибка", wxOK | wxICON_ERROR);
        return;
    }

    auto* clientData = static_cast<wxStringClientData*>(
        categoryChoice_->GetClientObject(categoryChoice_->GetSelection()));
    result_.categoryId = std::stoi(clientData->GetData().ToStdString());

    result_.period.day = 1;
    result_.period.month = monthCtrl_->GetValue();
    result_.period.year = yearCtrl_->GetValue();

    EndModal(wxID_OK);
}

Budget BudgetDialog::GetBudget() const { return result_; }

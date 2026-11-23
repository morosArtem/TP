#include "TransactionDialog.h"
#include "ui/common/Convert.h"
#include "core/Validation.h"

TransactionDialog::TransactionDialog(wxWindow* parent, FinanceManager& manager)
    : wxDialog(parent, wxID_ANY, "Транзакция", wxDefaultPosition, wxSize(300, 450)), manager_(manager)
{
    auto* sizer = new wxBoxSizer(wxVERTICAL);

    typeRadio_ = new wxRadioBox(this, wxID_ANY, "Тип", wxDefaultPosition, wxDefaultSize,
        { "Расход", "Доход" }, 1, wxRA_SPECIFY_COLS);
    sizer->Add(typeRadio_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Сумма:"), 0, wxLEFT | wxRIGHT, 10);
    amountCtrl_ = new wxSpinCtrlDouble(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
        wxSP_ARROW_KEYS, 1, 1000000000, 1, 0.01);
    sizer->Add(amountCtrl_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Категория:"), 0, wxLEFT | wxRIGHT, 10);
    categoryChoice_ = new wxChoice(this, wxID_ANY);
    sizer->Add(categoryChoice_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Дата:"), 0, wxLEFT | wxRIGHT, 10);
    dateCtrl_ = new wxDatePickerCtrl(this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition,
        wxDefaultSize, wxDP_DROPDOWN | wxDP_SHOWCENTURY);
    sizer->Add(dateCtrl_, 0, wxEXPAND | wxALL, 10);

    PopulateCategories();
    Bind(wxEVT_RADIOBOX, [this](wxCommandEvent&) { PopulateCategories(); });

    auto* btnSizer = CreateStdDialogButtonSizer(wxOK | wxCANCEL);
    sizer->Add(btnSizer, 0, wxEXPAND | wxALL, 10);

    Bind(wxEVT_BUTTON, &TransactionDialog::OnOk, this, wxID_OK);
    SetSizerAndFit(sizer);
}

void TransactionDialog::PopulateCategories() {
    categoryChoice_->Clear();
    std::string type = (typeRadio_->GetSelection() == 0) ? "expense" : "income";
    auto categories = manager_.getCategoriesByType(type);
    for (const auto& cat : categories) {
        int idx = categoryChoice_->Append(Convert::ToWx(cat.name),
            new wxStringClientData(std::to_string(cat.id)));
        if (idx == 0) categoryChoice_->SetSelection(0);
    }
}

void TransactionDialog::OnOk(wxCommandEvent&) {
    if (categoryChoice_->GetSelection() == wxNOT_FOUND) {
        wxMessageBox("Выберите категорию!", "Ошибка", wxOK | wxICON_ERROR);
        return;
    }

    result_.amount = amountCtrl_->GetValue();

    std::string amountErr = Validation::validateAmount(result_.amount);
    if (!amountErr.empty()) {
        wxMessageBox(Convert::ToWx(amountErr), "Ошибка", wxOK | wxICON_ERROR);
        return;
    }

    result_.type = (typeRadio_->GetSelection() == 0) ? "expense" : "income";

    auto* clientData = static_cast<wxStringClientData*>(
        categoryChoice_->GetClientObject(categoryChoice_->GetSelection()));
    result_.categoryId = std::stoi(clientData->GetData().ToStdString());

    result_.date = Convert::ToDate(dateCtrl_->GetValue());

    if (Validation::validateDate(result_.date).empty()) {
        EndModal(wxID_OK);
    }
    else {
        wxMessageBox("Некорректная дата", "Ошибка", wxOK | wxICON_ERROR);
    }
}

Transaction TransactionDialog::GetTransaction() const { return result_; }

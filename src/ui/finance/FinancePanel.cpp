#include "FinancePanel.h"
#include "TransactionDialog.h"
#include "ui/common/Format.h"
#include "ui/common/Convert.h"

enum { ID_ADD = 1001, ID_DELETE };

FinancePanel::FinancePanel(wxWindow* parent, FinanceManager& manager)
    : wxPanel(parent), manager_(manager)
{
    auto* mainSizer = new wxBoxSizer(wxVERTICAL);

    balanceLabel_ = new wxStaticText(this, wxID_ANY, "Баланс: 0");
    mainSizer->Add(balanceLabel_, 0, wxALL, 5);

    list_ = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
        wxLC_REPORT | wxLC_SINGLE_SEL);
    list_->InsertColumn(0, "Дата", wxLIST_FORMAT_LEFT, 100);
    list_->InsertColumn(1, "Сумма", wxLIST_FORMAT_RIGHT, 120);
    list_->InsertColumn(2, "Тип", wxLIST_FORMAT_LEFT, 100);
    list_->InsertColumn(3, "Категория", wxLIST_FORMAT_LEFT, 150);
    mainSizer->Add(list_, 1, wxEXPAND | wxALL, 5);

    auto* btnSizer = new wxBoxSizer(wxHORIZONTAL);
    btnSizer->Add(new wxButton(this, ID_ADD, "Добавить"), 0, wxRIGHT, 5);
    btnSizer->Add(new wxButton(this, ID_DELETE, "Удалить"), 0);
    mainSizer->Add(btnSizer, 0, wxALIGN_RIGHT | wxALL, 5);

    SetSizer(mainSizer);

    Bind(wxEVT_BUTTON, &FinancePanel::OnAdd, this, ID_ADD);
    Bind(wxEVT_BUTTON, &FinancePanel::OnDelete, this, ID_DELETE);

    RefreshData();
}

void FinancePanel::RefreshData() {
    list_->DeleteAllItems();
    auto transactions = manager_.getAllTransaction();
    long index = 0;
    for (const auto& t : transactions) {
        long item = list_->InsertItem(index++, Format::FormatDate(t.date));
        list_->SetItem(item, 1, Format::FormatMoney(t.amount));
        list_->SetItem(item, 2, t.type == "income" ? "Доход" : "Расход");

        auto catOpt = manager_.getCategory(t.categoryId);
        list_->SetItem(item, 3, catOpt ? Convert::ToWx(catOpt->name)
                                       : wxString::Format("(id=%d)", t.categoryId));

        if (t.type == "expense")
            list_->SetItemTextColour(item, *wxRED);

        list_->SetItemData(item, t.id);
    }
    balanceLabel_->SetLabel(Format::FormatMoney(manager_.getBalance(), "Баланс: "));
}

void FinancePanel::OnAdd(wxCommandEvent&) {
    TransactionDialog dlg(this, manager_);
    if (dlg.ShowModal() == wxID_OK) {
        manager_.addTransaction(dlg.GetTransaction());
        RefreshData();
    }
}

void FinancePanel::OnDelete(wxCommandEvent&) {
    long item = list_->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item == -1) return;

    int id = list_->GetItemData(item);
    if (wxMessageBox("Удалить транзакцию?", "Подтверждение",
            wxYES_NO | wxICON_QUESTION) != wxYES) {
        return;
    }

    manager_.removeTransaction(id);
    RefreshData();
}

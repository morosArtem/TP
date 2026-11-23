#include "BudgetPanel.h"
#include "BudgetDialog.h"
#include "ui/common/Format.h"
#include "ui/common/Convert.h"

enum { ID_ADD = 3001, ID_EDIT, ID_DELETE };

BudgetPanel::BudgetPanel(wxWindow* parent, FinanceManager& manager)
    : wxPanel(parent), manager_(manager)
{
    auto* mainSizer = new wxBoxSizer(wxVERTICAL);

    list_ = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
        wxLC_REPORT | wxLC_SINGLE_SEL);
    list_->InsertColumn(0, "Категория", wxLIST_FORMAT_LEFT, 200);
    list_->InsertColumn(1, "Лимит", wxLIST_FORMAT_RIGHT, 120);
    list_->InsertColumn(2, "Потрачено", wxLIST_FORMAT_RIGHT, 120);
    list_->InsertColumn(3, "Остаток", wxLIST_FORMAT_RIGHT, 120);
    mainSizer->Add(list_, 1, wxEXPAND | wxALL, 5);

    auto* btnSizer = new wxBoxSizer(wxHORIZONTAL);
    btnSizer->Add(new wxButton(this, ID_ADD, "Добавить"), 0, wxRIGHT, 5);
    btnSizer->Add(new wxButton(this, ID_EDIT, "Редактировать"), 0, wxRIGHT, 5);
    btnSizer->Add(new wxButton(this, ID_DELETE, "Удалить"), 0);
    mainSizer->Add(btnSizer, 0, wxALIGN_RIGHT | wxALL, 5);

    SetSizer(mainSizer);

    Bind(wxEVT_BUTTON, &BudgetPanel::OnAdd, this, ID_ADD);
    Bind(wxEVT_BUTTON, &BudgetPanel::OnEdit, this, ID_EDIT);
    Bind(wxEVT_BUTTON, &BudgetPanel::OnDelete, this, ID_DELETE);

    RefreshData();
}

void BudgetPanel::RefreshData() {
    list_->DeleteAllItems();

    auto budgets = manager_.getAllBudget();
    long index = 0;

    for (const auto& b : budgets) {
        auto catOpt = manager_.getCategory(b.categoryId);
        wxString catName = catOpt ? Convert::ToWx(catOpt->name) : wxString::Format("(id=%d)", b.categoryId);

        long item = list_->InsertItem(index++, catName);
        list_->SetItem(item, 1, Format::FormatMoney(b.limit));
        list_->SetItem(item, 2, Format::FormatMoney(manager_.getSpentForBudget(b.categoryId)));
        list_->SetItem(item, 3, Format::FormatMoney(manager_.getBudgetRemaining(b.categoryId)));

        if (manager_.getBudgetRemaining(b.categoryId) < 0) {
            list_->SetItemTextColour(item, *wxRED);
        }

        list_->SetItemData(item, b.categoryId);
    }
}

void BudgetPanel::OnAdd(wxCommandEvent&) {
    BudgetDialog dlg(this, manager_);
    if (dlg.ShowModal() == wxID_OK) {
        manager_.setBudget(dlg.GetBudget());
        RefreshData();
    }
}

void BudgetPanel::OnEdit(wxCommandEvent&) {
    long item = list_->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item == -1) return;

    int categoryId = list_->GetItemData(item);
    auto budgetOpt = manager_.getBudget(categoryId);
    if (!budgetOpt) return;

    BudgetDialog dlg(this, manager_, *budgetOpt);
    if (dlg.ShowModal() == wxID_OK) {
        manager_.setBudget(dlg.GetBudget());
        RefreshData();
    }
}

void BudgetPanel::OnDelete(wxCommandEvent&) {
    long item = list_->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item == -1) return;

    int categoryId = list_->GetItemData(item);

    if (wxMessageBox("Удалить бюджет этой категории?", "Подтверждение",
            wxYES_NO | wxICON_QUESTION) != wxYES) {
        return;
    }

    manager_.removeBudget(categoryId);
    RefreshData();
}

#include "BudgetPanel.h"
#include "BudgetDialog.h"
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/fl_ask.H>
#include <sstream>
#include <iomanip>

BudgetPanel::BudgetPanel(int x, int y, int w, int h, FinanceManager& manager)
    : Fl_Group(x, y, w, h), manager_(manager)
{
    browser_ = new Fl_Browser(x + 10, y + 10, w - 20, h - 60);
    browser_->type(FL_HOLD_BROWSER);
    browser_->column_char('\t'); // Этого достаточно для колонок

    widths_[0] = 200; widths_[1] = 100; widths_[2] = 100; widths_[3] = 100; widths_[4] = 0;
    browser_->column_widths(widths_);

    int btnY = y + h - 40;
    Fl_Button* btnSet = new Fl_Button(x + 10, btnY, 150, 30, "Установить бюджет");
    btnSet->callback(cb_set, this);

    Fl_Button* btnDelete = new Fl_Button(x + 170, btnY, 100, 30, "Удалить");
    btnDelete->callback(cb_delete, this);

    end();
    RefreshData();
}

void BudgetPanel::resize(int x, int y, int w, int h) {
    Fl_Group::resize(x, y, w, h);
    if (browser_) {
        widths_[0] = static_cast<int>(w * 0.35);
        widths_[1] = static_cast<int>(w * 0.20);
        widths_[2] = static_cast<int>(w * 0.20);
        widths_[3] = static_cast<int>(w * 0.25);
        browser_->column_widths(widths_);
    }
}

void BudgetPanel::RefreshData() {
    browser_->clear();
    browser_->add("Категория\tЛимит\tПотрачено\tОстаток");

    auto budgets = manager_.getAllBudget();

    for (const auto& b : budgets) {
        auto catOpt = manager_.getCategory(b.categoryId);
        std::string catName = catOpt ? catOpt->name : "Неизвестно";

        double spent = manager_.getSpentForBudget(b.categoryId);
        double remaining = manager_.getBudgetRemaining(b.categoryId);

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);

        oss << catName << "\t" << b.limit << "\t" << spent << "\t" << remaining;

        // ИСПРАВЛЕНО: сначала добавляем, потом берем индекс
        browser_->add(oss.str().c_str());
        int line = browser_->size(); // size() возвращает индекс последней строки (начиная с 1)

        browser_->data(line, (void*)(intptr_t)b.categoryId);
    }
}

int BudgetPanel::getSelectedCategoryId() {
    int line = browser_->value();
    if (line <= 1) return -1; // 1 - это заголовок
    return (int)(intptr_t)browser_->data(line);
}

void BudgetPanel::cb_set(Fl_Widget*, void* data) {
    BudgetPanel* p = (BudgetPanel*)data;
    int id = p->getSelectedCategoryId();

    if (id == -1) {
        BudgetDialog dlg(p->manager_);
        dlg.show();
        while (dlg.shown()) Fl::wait();
        if (dlg.isSaved_) {
            p->manager_.setBudget(dlg.GetBudget());
            p->RefreshData();
        }
    }
    else {
        auto budgetOpt = p->manager_.getBudget(id);
        if (budgetOpt) {
            BudgetDialog dlg(p->manager_, &(*budgetOpt));
            dlg.show();
            while (dlg.shown()) Fl::wait();
            if (dlg.isSaved_) {
                p->manager_.setBudget(dlg.GetBudget());
                p->RefreshData();
            }
        }
    }
}

void BudgetPanel::cb_delete(Fl_Widget*, void* data) {
    BudgetPanel* p = (BudgetPanel*)data;
    int id = p->getSelectedCategoryId();
    if (id != -1 && fl_choice("Удалить бюджет?", "Нет", "Да", nullptr) == 1) {
        p->manager_.removeBudget(id);
        p->RefreshData();
    }
}
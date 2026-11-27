#include "FinancePanel.h"
#include "TransactionDialog.h"
#include "BudgetPanel.h"
#include "ui/common/FlHelpers.h"
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>
#include <sstream>
#include <iomanip>

FinancePanel::FinancePanel(int x, int y, int w, int h, FinanceManager& manager)
    : Fl_Group(x, y, w, h), manager_(manager)
{
    balanceLabel_ = new Fl_Box(x + 10, y + 10, w - 20, 30, "Баланс: 0.00");
    balanceLabel_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    balanceLabel_->box(FL_FLAT_BOX);
    balanceLabel_->labelfont(FL_HELVETICA_BOLD);
    balanceLabel_->labelsize(16);

    browser_ = new Fl_Browser(x + 10, y + 50, w - 20, h - 100);
    browser_->type(FL_HOLD_BROWSER);
    browser_->column_char('\t');

    widths_[0] = 100; widths_[1] = 200; widths_[2] = 100; widths_[3] = 100; widths_[4] = 0;
    browser_->column_widths(widths_);

    int btnY = y + h - 40;
    Fl_Button* btnAdd = new Fl_Button(x + 10, btnY, 100, 30, "Добавить");
    btnAdd->callback(cb_add, this);

    Fl_Button* btnDelete = new Fl_Button(x + 120, btnY, 100, 30, "Удалить");
    btnDelete->callback(cb_delete, this);
    end();
    RefreshData();
}

void FinancePanel::resize(int x, int y, int w, int h) {
    Fl_Group::resize(x, y, w, h); // Сначала вызываем базовый resize

    if (browser_) {
        // Распределяем ширину в процентах (например, 15%, 40%, 20%, 25%)
        widths_[0] = static_cast<int>(w * 0.15);
        widths_[1] = static_cast<int>(w * 0.40);
        widths_[2] = static_cast<int>(w * 0.20);
        widths_[3] = static_cast<int>(w * 0.25);
        browser_->column_widths(widths_);
    }
}


void FinancePanel::RefreshData() {
    browser_->clear();
    browser_->add("Дата\tКатегория\tТип\tСумма");

    auto transactions = manager_.getAllTransaction();
    auto categories = manager_.getAllCategories();

    for (const auto& t : transactions) {
        std::string catName = "Неизвестно";
        for (const auto& c : categories) {
            if (c.id == t.categoryId) { catName = c.name; break; }
        }

        std::string type = (t.type == "income") ? "Доход" : "Расход";

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << t.amount;

        std::string row = dateToString(t.date) + "\t" + catName + "\t" + type + "\t" + oss.str();
        browser_->add(row.c_str());
        int line = browser_->size(); // size() возвращает индекс последней строки
        browser_->data(line, (void*)(intptr_t)t.id);
    }

    std::ostringstream bal;
    bal << "Баланс: " << std::fixed << std::setprecision(2) << manager_.getBalance() << " руб.";
    balanceLabel_->copy_label(bal.str().c_str());
}

int FinancePanel::getSelectedId() {
    int line = browser_->value();
    if (line <= 1) return -1;
    return (int)(intptr_t)browser_->data(line);
}

void FinancePanel::cb_add(Fl_Widget*, void* data) {
    FinancePanel* p = (FinancePanel*)data;
    TransactionDialog dlg(p->manager_);
    dlg.show();
    while (dlg.shown()) Fl::wait();

    if (dlg.isSaved_) {
        p->manager_.addTransaction(dlg.GetTransaction());
        p->RefreshData(); // Обновляем транзакции

        // НОВОЕ: Обновляем бюджеты, если они открыты
        if (p->budgetPanel_) {
            p->budgetPanel_->RefreshData();
        }
    }
}

// Найди метод cb_delete и измени его:
void FinancePanel::cb_delete(Fl_Widget*, void* data) {
    FinancePanel* p = (FinancePanel*)data;
    int id = p->getSelectedId();
    if (id != -1 && fl_choice("Удалить транзакцию?", "Нет", "Да", nullptr) == 1) {
        p->manager_.removeTransaction(id);
        p->RefreshData(); // Обновляем транзакции

        // НОВОЕ: Обновляем бюджеты
        if (p->budgetPanel_) {
            p->budgetPanel_->RefreshData();
        }
    }
}
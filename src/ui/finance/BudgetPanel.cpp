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
    browser_->type(FL_HOLD_BROWSER);       // выбор одной строки кликом
    browser_->column_char('\t');           // разделитель колонок — табуляция
    // ⚠️ column_widths убран — колонки будут «плясать» в зависимости от текста.
    //    Для ровных колонок лучше Fl_Table.

    int btnY = y + h - 40;
    Fl_Button* btnSet = new Fl_Button(x + 10, btnY, 150, 30, "Установить бюджет");
    btnSet->callback(cb_set, this);

    Fl_Button* btnDelete = new Fl_Button(x + 170, btnY, 100, 30, "Удалить");
    btnDelete->callback(cb_delete, this);

    end();
    RefreshData();
}

void BudgetPanel::RefreshData() {
    browser_->clear();
    // ⚠️ Заголовок — обычная строка. При прокрутке уедет вверх.
    //    Лучше вынести в отдельный Fl_Box над браузером.
    browser_->add("Категория\tЛимит\tПотрачено\tОстаток");

    auto budgets = manager_.getAllBudget();

    for (const auto& b : budgets) {
        // Имя категории (или заглушка, если категория удалена).
        auto catOpt = manager_.getCategory(b.categoryId);
        std::string catName = catOpt ? catOpt->name : "Неизвестно";

        // Расчётные значения из FinanceManager.
        double spent     = manager_.getSpentForBudget(b.categoryId);
        double remaining = manager_.getBudgetRemaining(b.categoryId);

        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << catName << "\t" << b.limit << "\t" << spent << "\t" << remaining;

        // Сначала добавляем строку, потом узнаём её индекс — иначе data()
        // привяжется не к той строке.
        browser_->add(oss.str().c_str());
        int line = browser_->size();

        // Сохраняем id категории в data строки (intptr_t — чтобы уместить int в void*).
        browser_->data(line, (void*)(intptr_t)b.categoryId);
    }
}

int BudgetPanel::getSelectedCategoryId() {
    int line = browser_->value();
    if (line <= 1) return -1;   // 1 — заголовок
    return (int)(intptr_t)browser_->data(line);
}

void BudgetPanel::cb_set(Fl_Widget*, void* data) {
    BudgetPanel* p = (BudgetPanel*)data;
    int id = p->getSelectedCategoryId();

    if (id == -1) {
        // Ничего не выбрано → создаём новый бюджет.
        BudgetDialog dlg(p->manager_);
        dlg.show();
        // Ждём, пока диалог не закроется (модальный цикл).
        while (dlg.shown()) Fl::wait();
        if (dlg.isSaved_) {
            p->manager_.setBudget(dlg.GetBudget());
            p->RefreshData();
        }
    } else {
        // Выбран бюджет → редактируем существующий.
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
    // fl_choice возвращает 1 для второй кнопки («Да»).
    if (id != -1 && fl_choice("Удалить бюджет?", "Нет", "Да", nullptr) == 1) {
        p->manager_.removeBudget(id);
        p->RefreshData();
    }
}

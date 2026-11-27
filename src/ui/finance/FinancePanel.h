#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Box.H>
#include "core/FinanceManager.h"

class BudgetPanel;   // forward declaration — не тянем весь заголовок

class FinancePanel : public Fl_Group {
public:
    FinancePanel(int x, int y, int w, int h, FinanceManager& manager);
    void RefreshData();

    // Связка с вкладкой «Бюджеты»: после изменения транзакций
    // FinancePanel вызовет budgetPanel_->RefreshData().
    // Может быть nullptr — тогда обновление бюджетов пропускается.
    void setBudgetPanel(BudgetPanel* bp) { budgetPanel_ = bp; }

private:
    FinanceManager& manager_;
    Fl_Browser* browser_;         // таблица транзакций
    Fl_Box*     balanceLabel_;    // строка «Баланс: ...»
    BudgetPanel* budgetPanel_ = nullptr;

    static void cb_add(Fl_Widget*, void* data);
    static void cb_delete(Fl_Widget*, void* data);

    int getSelectedId();   // id транзакции или -1
};

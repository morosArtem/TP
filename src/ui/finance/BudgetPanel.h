#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include "core/FinanceManager.h"

class BudgetPanel : public Fl_Group {
public:
    BudgetPanel(int x, int y, int w, int h, FinanceManager& manager);

    // Перерисовывает список бюджетов (вызывается также из FinancePanel
    // после изменения транзакций).
    void RefreshData();

private:
    FinanceManager& manager_;
    Fl_Browser* browser_;   // таблица: Категория | Лимит | Потрачено | Остаток

    static void cb_set(Fl_Widget*, void* data);
    static void cb_delete(Fl_Widget*, void* data);

    // Возвращает id категории выбранной строки или -1 (заголовок/пусто).
    int getSelectedCategoryId();
};

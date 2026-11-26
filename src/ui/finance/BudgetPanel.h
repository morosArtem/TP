#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include "core/FinanceManager.h"

class BudgetPanel : public Fl_Group {
public:
    BudgetPanel(int x, int y, int w, int h, FinanceManager& manager);
    void RefreshData();

private:
    FinanceManager& manager_;
    Fl_Browser* browser_;

    static void cb_set(Fl_Widget*, void* data);
    static void cb_delete(Fl_Widget*, void* data);

    int getSelectedCategoryId();
};
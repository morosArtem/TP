#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Box.H>
#include "core/FinanceManager.h"


class BudgetPanel;

class FinancePanel : public Fl_Group {
public:
    FinancePanel(int x, int y, int w, int h, FinanceManager& manager);
    void RefreshData();

    void setBudgetPanel(BudgetPanel* bp) { budgetPanel_ = bp; }

    void resize(int x, int y, int w, int h) override;

private:
    FinanceManager& manager_;
    Fl_Browser* browser_;
    Fl_Box* balanceLabel_;
    BudgetPanel* budgetPanel_ = nullptr;

    int widths_[5];

    static void cb_add(Fl_Widget*, void* data);
    static void cb_delete(Fl_Widget*, void* data);

    int getSelectedId();
};
#pragma once
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input_Choice.H> // Добавлено для ввода текста
#include "models/Budget.h"
#include "core/FinanceManager.h"
#include <vector>

class BudgetDialog : public Fl_Window {
public:
    BudgetDialog(FinanceManager& manager, const Budget* existingBudget = nullptr);
    Budget GetBudget() const { return result_; }
    bool isSaved_ = false;

private:
    FinanceManager& manager_;
    Budget result_;
    Fl_Input_Choice* categoryChoice_; // Изменено на Fl_Input_Choice
    Fl_Input* limitInput_;
    Fl_Input* periodInput_;
    std::vector<Category> expenseCategories_;

    static void cb_save(Fl_Widget*, void* data);
    void OnSave();
};
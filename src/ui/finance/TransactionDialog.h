#pragma once
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input_Choice.H> // Добавлено для ввода текста
#include "models/Transaction.h"
#include "core/FinanceManager.h"
#include "models/Task.h"
#include <vector>

class TransactionDialog : public Fl_Window {
public:
    TransactionDialog(FinanceManager& manager);
    Transaction GetTransaction() const { return result_; }
    bool isSaved_ = false;

private:
    FinanceManager& manager_;
    Transaction result_;

    Fl_Input* amountInput_;
    Fl_Input* dateInput_;
    Fl_Choice* typeChoice_;
    Fl_Input_Choice* categoryChoice_; // Изменено на Fl_Input_Choice

    std::vector<Category> currentCategories_;

    static void cb_type_changed(Fl_Widget*, void* data);
    static void cb_save(Fl_Widget*, void* data);

    void UpdateCategories();
    void OnSave();
};
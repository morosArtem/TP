#pragma once
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input_Choice.H>   // нужен для ввода текста + выпадающего списка
#include "models/Budget.h"
#include "core/FinanceManager.h"
#include <vector>

class BudgetDialog : public Fl_Window {
public:
    // existingBudget == nullptr  -> режим создания
    // existingBudget != nullptr  -> режим редактирования (поля заполняются)
    BudgetDialog(FinanceManager& manager, const Budget* existingBudget = nullptr);

    Budget GetBudget() const { return result_; }

    // Флаг «пользователь нажал Сохранить».
    // Вызывающая панель проверяет его после закрытия диалога.
    bool isSaved_ = false;

private:
    FinanceManager& manager_;
    Budget result_;                              // накапливаемые значения
    Fl_Input_Choice* categoryChoice_;             // можно выбрать или ввести новую
    Fl_Input* limitInput_;
    Fl_Input* periodInput_;                       // формат ММ.ГГГГ
    std::vector<Category> expenseCategories_;     // только расходные категории

    static void cb_save(Fl_Widget*, void* data);
    void OnSave();
};

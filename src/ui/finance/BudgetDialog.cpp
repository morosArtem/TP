#include "BudgetDialog.h"
#include "ui/common/FlHelpers.h"
#include "core/Validation.h"
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>
#include <FL/Fl_Box.H>
#include <sstream>
#include <iomanip>

BudgetDialog::BudgetDialog(FinanceManager& manager, const Budget* existingBudget)
    : Fl_Window(320, 240, existingBudget ? "Редактировать бюджет" : "Новый бюджет"), manager_(manager)
{
    set_modal();

    expenseCategories_ = manager_.getCategoriesByType("expense");

    new Fl_Box(10, 10, 100, 25, "Категория:");
    categoryChoice_ = new Fl_Input_Choice(120, 10, 180, 25); // Изменено
    for (const auto& cat : expenseCategories_) {
        categoryChoice_->add(cat.name.c_str());
    }

    new Fl_Box(10, 45, 100, 25, "Лимит (руб):");
    limitInput_ = new Fl_Input(120, 45, 180, 25);

    new Fl_Box(10, 80, 100, 25, "Период (ММ.ГГГГ):");
    periodInput_ = new Fl_Input(120, 80, 180, 25);

    if (existingBudget) {
        result_ = *existingBudget;
        limitInput_->value(std::to_string(result_.limit).c_str());

        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(2) << result_.period.month << "."
            << std::setw(4) << result_.period.year;
        periodInput_->value(oss.str().c_str());

        for (size_t i = 0; i < expenseCategories_.size(); ++i) {
            if (expenseCategories_[i].id == result_.categoryId) {
                categoryChoice_->value(static_cast<int>(i));
                break;
            }
        }
    }
    else {
        if (!expenseCategories_.empty()) categoryChoice_->value(0);
        periodInput_->value("11.2026");
    }

    Fl_Button* btnSave = new Fl_Button(110, 180, 90, 30, "Сохранить");
    btnSave->callback(cb_save, this);

    Fl_Button* btnCancel = new Fl_Button(210, 180, 90, 30, "Отмена");
    btnCancel->callback([](Fl_Widget*, void* data) { ((BudgetDialog*)data)->hide(); }, this);

    end();
}

void BudgetDialog::cb_save(Fl_Widget*, void* data) { ((BudgetDialog*)data)->OnSave(); }

void BudgetDialog::OnSave() {
    std::string catName = categoryChoice_->value();
    if (catName.empty()) {
        fl_alert("Введите или выберите категорию!");
        return;
    }

    int limit = 0;
    try {
        limit = std::stoi(limitInput_->value());
    }
    catch (...) {
        fl_alert("Некорректный лимит!");
        return;
    }

    if (limit <= 0) {
        fl_alert("Лимит должен быть больше нуля!");
        return;
    }

    int month = 1, year = 2026;
    char dot;
    std::istringstream iss(periodInput_->value());
    if (!(iss >> month >> dot >> year) || dot != '.') {
        fl_alert("Неверный формат периода! Используйте ММ.ГГГГ");
        return;
    }

    // Поиск ID категории по имени
    int catId = -1;
    for (const auto& c : expenseCategories_) {
        if (c.name == catName) { catId = c.id; break; }
    }

    // Если категории нет, создаем новую
    if (catId == -1) {
        Category newCat{ 0, catName, "expense" };
        catId = manager_.addCategory(newCat);
    }

    result_.categoryId = catId;
    result_.limit = limit;
    result_.period = { 1, month, year };

    isSaved_ = true;
    hide();
}
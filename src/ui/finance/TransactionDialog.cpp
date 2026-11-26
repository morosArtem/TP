#include "TransactionDialog.h"
#include "ui/common/FlHelpers.h"
#include "core/Validation.h"
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/fl_ask.H>
#include <sstream>

TransactionDialog::TransactionDialog(FinanceManager& manager)
    : Fl_Window(320, 350, "Транзакция"), manager_(manager)
{
    set_modal();
    result_.amount = 0;
    result_.date = Task::currentDate(); // Используем текущую дату

    new Fl_Box(10, 10, 100, 25, "Тип:");
    typeChoice_ = new Fl_Choice(120, 10, 180, 25);
    typeChoice_->add("Расход|Доход");
    typeChoice_->value(0); // Расход
    typeChoice_->callback(cb_type_changed, this);

    new Fl_Box(10, 45, 100, 25, "Сумма:");
    amountInput_ = new Fl_Input(120, 45, 180, 25);
    amountInput_->value("0.00");

    new Fl_Box(10, 80, 100, 25, "Категория:");
    categoryChoice_ = new Fl_Input_Choice(120, 80, 180, 25); // Изменено

    new Fl_Box(10, 115, 100, 25, "Дата (ДД.ММ.ГГГГ):");
    dateInput_ = new Fl_Input(120, 115, 180, 25);
    dateInput_->value(dateToString(result_.date).c_str());

    Fl_Button* btnSave = new Fl_Button(110, 300, 90, 30, "Сохранить");
    btnSave->callback(cb_save, this);

    Fl_Button* btnCancel = new Fl_Button(210, 300, 90, 30, "Отмена");
    btnCancel->callback([](Fl_Widget*, void* data) { ((TransactionDialog*)data)->hide(); }, this);

    UpdateCategories();
    end();
}

void TransactionDialog::cb_type_changed(Fl_Widget*, void* data) {
    ((TransactionDialog*)data)->UpdateCategories();
}

void TransactionDialog::UpdateCategories() {
    categoryChoice_->clear();
    currentCategories_.clear();

    std::string type = (typeChoice_->value() == 0) ? "expense" : "income";
    currentCategories_ = manager_.getCategoriesByType(type);

    for (const auto& cat : currentCategories_) {
        categoryChoice_->add(cat.name.c_str());
    }
    if (!currentCategories_.empty()) {
        categoryChoice_->value(0);
    }
}

void TransactionDialog::cb_save(Fl_Widget*, void* data) { ((TransactionDialog*)data)->OnSave(); }

void TransactionDialog::OnSave() {
    std::string catName = categoryChoice_->value();
    if (catName.empty()) {
        fl_alert("Введите или выберите категорию!");
        return;
    }

    double amount = 0.0;
    try {
        amount = std::stod(amountInput_->value());
    }
    catch (...) {
        fl_alert("Некорректная сумма!");
        return;
    }

    std::string errAmt = Validation::validateAmount(amount);
    if (!errAmt.empty()) {
        fl_alert("%s", errAmt.c_str());
        return;
    }

    Date d = stringToDate(dateInput_->value());
    std::string errDate = Validation::validateDate(d);
    if (!errDate.empty()) {
        fl_alert("%s", errDate.c_str());
        return;
    }

    // Поиск ID категории по имени
    int catId = -1;
    for (const auto& c : currentCategories_) {
        if (c.name == catName) { catId = c.id; break; }
    }

    std::string type = (typeChoice_->value() == 0) ? "expense" : "income";

    // Если категории нет, создаем новую
    if (catId == -1) {
        Category newCat{ 0, catName, type };
        catId = manager_.addCategory(newCat);
    }

    result_.amount = amount;
    result_.date = d;
    result_.type = type;
    result_.categoryId = catId;

    isSaved_ = true;
    hide();
}
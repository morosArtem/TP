#include "TaskDialog.h"
#include "ui/common/FlHelpers.h"
#include "core/Validation.h"
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>
#include <FL/Fl_Box.H>

TaskDialog::TaskDialog(const Task& task) : Fl_Window(320, 340, "Задача") {
    result_ = task;
    set_modal();

    new Fl_Box(10, 10, 100, 25, "Название:");
    titleInput_ = new Fl_Input(120, 10, 180, 25);
    titleInput_->value(result_.title.c_str());

    new Fl_Box(10, 45, 100, 25, "Описание:");
    descInput_ = new Fl_Input(120, 45, 180, 60);
    descInput_->type(FL_MULTILINE_INPUT);
    descInput_->value(result_.description.c_str());

    new Fl_Box(10, 115, 100, 25, "Дедлайн:");
    dateInput_ = new Fl_Input(120, 115, 180, 25);
    dateInput_->value(dateToString(result_.deadline).c_str());

    new Fl_Box(10, 150, 100, 25, "Приоритет:");
    priorityChoice_ = new Fl_Choice(120, 150, 180, 25);
    priorityChoice_->add("Низкий|Средний|Высокий");
    priorityChoice_->value(static_cast<int>(result_.priority) - 1);

    completedCheck_ = new Fl_Check_Button(120, 185, 150, 25, "Выполнено");
    completedCheck_->value(result_.completed ? 1 : 0);

    Fl_Button* btnSave = new Fl_Button(110, 290, 90, 30, "Сохранить");
    btnSave->callback(cb_save, this);

    Fl_Button* btnCancel = new Fl_Button(210, 290, 90, 30, "Отмена");
    btnCancel->callback([](Fl_Widget*, void* data) { ((TaskDialog*)data)->hide(); }, this);

    end();
}

void TaskDialog::cb_save(Fl_Widget*, void* data) { ((TaskDialog*)data)->OnSave(); }

void TaskDialog::OnSave() {
    std::string title = titleInput_->value();
    std::string errTitle = Validation::validateTaskTitle(title);
    if (!errTitle.empty()) {
        fl_alert("%s", errTitle.c_str());
        return;
    }

    Date d = stringToDate(dateInput_->value());
    std::string errDate = Validation::validateDate(d);
    if (!errDate.empty()) {
        fl_alert("%s", errDate.c_str());
        return;
    }

    result_.title = title;
    result_.description = descInput_->value();
    result_.deadline = d;
    result_.priority = static_cast<Priority>(priorityChoice_->value() + 1);
    result_.completed = (completedCheck_->value() == 1);

    isSaved_ = true;
    hide();
}
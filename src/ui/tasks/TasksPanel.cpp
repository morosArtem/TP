#include "TasksPanel.h"
#include "TaskDialog.h"
#include "ui/common/FlHelpers.h"
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>

TasksPanel::TasksPanel(int x, int y, int w, int h, TaskManager& manager)
    : Fl_Group(x, y, w, h), manager_(manager)
{
    browser_ = new Fl_Browser(x + 10, y + 10, w - 20, h - 60);
    browser_->type(FL_HOLD_BROWSER);
    browser_->column_char('\t');

    widths_[0] = 250; widths_[1] = 100; widths_[2] = 100; widths_[3] = 100; widths_[4] = 0;
    browser_->column_widths(widths_);

    int btnY = y + h - 40;
    Fl_Button* btnAdd = new Fl_Button(x + 10, btnY, 90, 30, "Добавить");
    btnAdd->callback(cb_add, this);

    Fl_Button* btnEdit = new Fl_Button(x + 110, btnY, 90, 30, "Изменить");
    btnEdit->callback(cb_edit, this);

    Fl_Button* btnComplete = new Fl_Button(x + 210, btnY, 100, 30, "Выполнено");
    btnComplete->callback(cb_complete, this);

    Fl_Button* btnDelete = new Fl_Button(x + 320, btnY, 90, 30, "Удалить");
    btnDelete->callback(cb_delete, this);

    end();
    RefreshData();
}

void TasksPanel::resize(int x, int y, int w, int h) {
    Fl_Group::resize(x, y, w, h);
    if (browser_) {
        widths_[0] = static_cast<int>(w * 0.40);
        widths_[1] = static_cast<int>(w * 0.20);
        widths_[2] = static_cast<int>(w * 0.20);
        widths_[3] = static_cast<int>(w * 0.20);
        browser_->column_widths(widths_);
    }
}

void TasksPanel::RefreshData() {
    browser_->clear();
    browser_->add("Название\tДедлайн\tПриоритет\tСтатус");

    auto tasks = manager_.getAllTask();
    for (const auto& t : tasks) {
        std::string priority = (t.priority == Priority::High) ? "Высокий" : (t.priority == Priority::Medium ? "Средний" : "Низкий");
        std::string status = t.completed ? "Готово" : (t.isOverdue() ? "[ПРОСРОЧЕНО]" : "В процессе");

        std::string row = t.title + "\t" + dateToString(t.deadline) + "\t" + priority + "\t" + status;
        browser_->add(row.c_str());
        int line = browser_->size(); // Берем индекс только что добавленной строки
        browser_->data(line, (void*)(intptr_t)t.id);
    }
}

int TasksPanel::getSelectedId() {
    int line = browser_->value();
    if (line <= 1) return -1; // Строка 1 - заголовок
    return (int)(intptr_t)browser_->data(line);
}

void TasksPanel::cb_add(Fl_Widget*, void* data) {
    TasksPanel* p = (TasksPanel*)data;
    TaskDialog dlg({ 0, "", "", Task::currentDate(), Priority::Medium, false });
    dlg.show();
    while (dlg.shown()) Fl::wait();
    if (dlg.isSaved_) {
        p->manager_.addTask(dlg.GetTask());
        p->RefreshData();
    }
}

void TasksPanel::cb_edit(Fl_Widget*, void* data) {
    TasksPanel* p = (TasksPanel*)data;
    int id = p->getSelectedId();
    if (id == -1) return;

    auto taskOpt = p->manager_.getTask(id);
    if (!taskOpt) return;

    TaskDialog dlg(*taskOpt);
    dlg.show();
    while (dlg.shown()) Fl::wait();
    if (dlg.isSaved_) {
        p->manager_.updateTask(dlg.GetTask());
        p->RefreshData();
    }
}

void TasksPanel::cb_delete(Fl_Widget*, void* data) {
    TasksPanel* p = (TasksPanel*)data;
    int id = p->getSelectedId();
    if (id != -1 && fl_choice("Удалить задачу?", "Нет", "Да", nullptr) == 1) {
        p->manager_.removeTask(id);
        p->RefreshData();
    }
}

void TasksPanel::cb_complete(Fl_Widget*, void* data) {
    TasksPanel* p = (TasksPanel*)data;
    int id = p->getSelectedId();
    if (id != -1) {
        auto taskOpt = p->manager_.getTask(id);
        if (taskOpt) {
            Task t = *taskOpt;
            t.completed = true;
            p->manager_.updateTask(t);
            p->RefreshData();
        }
    }
}
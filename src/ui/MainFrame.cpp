#include "MainFrame.h"
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Group.H>
#include "ui/tasks/TasksPanel.h"
#include "ui/finance/FinancePanel.h"
#include "ui/finance/BudgetPanel.h"

MainWindow::MainWindow(TaskManager& tm, FinanceManager& fm, IStorage* storage)
    : Fl_Window(850, 600, "Helper App"), tm_(tm), fm_(fm), storage_(storage)
{
    Fl_Tabs* tabs = new Fl_Tabs(10, 10, 830, 580);

    // Вкладка 1: Задачи
    Fl_Group* taskGroup = new Fl_Group(10, 35, 830, 555, "Задачи");
    taskGroup->begin();
    new TasksPanel(10, 35, 830, 555, tm_);
    taskGroup->end();

    // Вкладка 2: Финансы (Транзакции)
    Fl_Group* finGroup = new Fl_Group(10, 35, 830, 555, "Финансы");
    finGroup->begin();
    // ВАЖНО: Сохраняем указатель в переменную finPanel
    FinancePanel* finPanel = new FinancePanel(10, 35, 830, 555, fm_);
    finGroup->end();

    // Вкладка 3: Бюджеты
    Fl_Group* budgetGroup = new Fl_Group(10, 35, 830, 555, "Бюджеты");
    budgetGroup->begin();
    // ВАЖНО: Сохраняем указатель в переменную budgetPanel
    BudgetPanel* budgetPanel = new BudgetPanel(10, 35, 830, 555, fm_);
    budgetGroup->end();

    // ВАЖНО: Связываем их (теперь переменные finPanel и budgetPanel существуют)
    finPanel->setBudgetPanel(budgetPanel);

    tabs->end();
    end();

    // Привязываем обработчик закрытия окна
    callback(cb_close, this);
}

void MainWindow::cb_close(Fl_Widget* w, void* data) {
    MainWindow* win = (MainWindow*)data;
    // Сохраняем данные прямо перед закрытием
    if (win->storage_) {
        win->storage_->save(win->tm_, win->fm_);
    }
    win->hide();
}
#include "MainFrame.h"
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Group.H>
#include "ui/tasks/TasksPanel.h"
#include "ui/finance/FinancePanel.h"
#include "ui/finance/BudgetPanel.h"

MainWindow::MainWindow(TaskManager& tm, FinanceManager& fm, IStorage* storage)
    : Fl_Window(850, 600, "Helper App"),
      tm_(tm), fm_(fm), storage_(storage)
{
    // Контейнер вкладок занимает почти всё окно.
    Fl_Tabs* tabs = new Fl_Tabs(10, 10, 830, 580);

    // ---------- Вкладка 1: Задачи ----------
    Fl_Group* taskGroup = new Fl_Group(10, 35, 830, 555, "Задачи");
    taskGroup->begin();                       // все виджеты внутри — дети группы
    new TasksPanel(10, 35, 830, 555, tm_);     // панель сама наполняется в конструкторе
    taskGroup->end();

    // ---------- Вкладка 2: Финансы (Транзакции) ----------
    Fl_Group* finGroup = new Fl_Group(10, 35, 830, 555, "Финансы");
    finGroup->begin();
    // Сохраняем указатель, чтобы потом связать с BudgetPanel.
    FinancePanel* finPanel = new FinancePanel(10, 35, 830, 555, fm_);
    finGroup->end();

    // ---------- Вкладка 3: Бюджеты ----------
    Fl_Group* budgetGroup = new Fl_Group(10, 35, 830, 555, "Бюджеты");
    budgetGroup->begin();
    BudgetPanel* budgetPanel = new BudgetPanel(10, 35, 830, 555, fm_);
    budgetGroup->end();

    // Связываем панели: при добавлении/удалении транзакции
    // FinancePanel вызовет budgetPanel_->RefreshData().
    // Это устраняет рассинхронизацию «потрачено/остаток» на вкладке Бюджеты.
    finPanel->setBudgetPanel(budgetPanel);

    tabs->end();
    end();   // закрываем группу самого окна

    // Привязываем обработчик закрытия окна (крестик / Alt+F4).
    callback(cb_close, this);
}

void MainWindow::cb_close(Fl_Widget* w, void* data) {
    MainWindow* win = (MainWindow*)data;

    // Сохраняем данные прямо перед закрытием.
    // Это гарантирует, что изменения не потеряются, даже если
    // App::run() по какой-то причине не выполнится до конца.
    if (win->storage_) {
        win->storage_->save(win->tm_, win->fm_);
    }

    // hide() скрывает окно, что приводит к выходу из Fl::run().
    // ⚠️ hide() НЕ удаляет окно — его удалит App::~App().
    win->hide();
}

#pragma once
#include <FL/Fl_Window.H>
#include "core/TaskManager.h"
#include "core/FinanceManager.h"
#include "data/IStorage.h"

class MainWindow : public Fl_Window {
public:
    // Конструктор строит вкладки (Задачи / Финансы / Бюджеты)
    // и связывает FinancePanel с BudgetPanel для синхронизации.
    MainWindow(TaskManager& tm, FinanceManager& fm, IStorage* storage);

private:
    // Ссылки на менеджеры — окно НЕ владеет ими (владеет App).
    TaskManager&    tm_;
    FinanceManager& fm_;

    // Указатель на хранилище — используется только в cb_close для save().
    // Может быть nullptr (тогда сохранение пропускается) — см. cb_close.
    IStorage* storage_;

    // Обработчик закрытия окна (static — требование FLTK для callback).
    static void cb_close(Fl_Widget* w, void* data);
};

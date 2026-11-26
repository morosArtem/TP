#pragma once
#include <FL/Fl_Window.H>
#include "core/TaskManager.h"
#include "core/FinanceManager.h"
#include "data/IStorage.h"

class MainWindow : public Fl_Window {
public:
    MainWindow(TaskManager& tm, FinanceManager& fm, IStorage* storage);

private:
    TaskManager& tm_;
    FinanceManager& fm_;
    IStorage* storage_;

    // Обработчик закрытия окна
    static void cb_close(Fl_Widget* w, void* data);
};
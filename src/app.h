#pragma once
#include "core/TaskManager.h"
#include "core/FinanceManager.h"
#include "data/JsonStorage.h"
#include "ui/MainFrame.h"

class App {
public:
    App();
    ~App();

    // «апускает главный цикл FLTK и возвращает код выхода
    int run(int argc, char** argv);

private:
    TaskManager tm_;
    FinanceManager fm_;
    JsonStorage storage_;
    MainWindow* window_;
};
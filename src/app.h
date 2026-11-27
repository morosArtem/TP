#pragma once
#include "core/TaskManager.h"
#include "core/FinanceManager.h"
#include "data/JsonStorage.h"
#include "ui/MainFrame.h"

class App {
public:
    App();          // загружает данные и создаёт окно
    ~App();         // удаляет окно

    // Запускает главный цикл FLTK и возвращает код выхода.
    // После закрытия окна сохраняет данные на диск.
    int run(int argc, char** argv);

private:
    // Порядок объявления важен: менеджеры и хранилище должны быть
    // созданы ДО окна, т.к. MainWindow получает на них ссылки/указатели.
    TaskManager    tm_;
    FinanceManager fm_;
    JsonStorage    storage_;
    MainWindow*    window_;   // владеем окном вручную (см. деструктор)
};

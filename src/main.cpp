#include "app.h"

int main(int argc, char** argv) {
    // Создаём приложение на стеке.
    // Конструктор App загружает данные из data.json и строит главное окно.
    App application;

    // run() запускает цикл FLTK (блокирует поток до закрытия окна),
    // затем сохраняет данные и возвращает код выхода.
    return application.run(argc, argv);
}

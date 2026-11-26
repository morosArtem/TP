#include "app.h"
#include <FL/Fl.H>

App::App() : storage_("data.json") {
    // 1. Загружаем данные из файла
    storage_.load(tm_, fm_);

    // 2. Создаём главное окно, передавая ему менеджеры и хранилище
    window_ = new MainWindow(tm_, fm_, &storage_);
}

App::~App() {
    delete window_;
}

int App::run(int argc, char** argv) {
    // Показываем окно
    window_->show(argc, argv);

    // Запускаем цикл обработки событий FLTK (блокирует поток до закрытия окна)
    int ret = Fl::run();

    // После закрытия окна сохраняем данные на диск
    storage_.save(tm_, fm_);

    return ret;
}
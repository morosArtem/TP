#include "app.h"
#include "ui/MainFrame.h"

bool HelperApp::OnInit() {
    if (!wxApp::OnInit()) return false;

    storage_ = std::make_unique<JsonStorage>("data.json");

    storage_->load(taskManager_, financeManager_);

    auto* frame = new MainFrame(taskManager_, financeManager_);
    frame->Show(true);

    return true;
}

int HelperApp::OnExit() {

    if (storage_) {
        storage_->save(taskManager_, financeManager_);
    }
    return wxApp::OnExit();

}
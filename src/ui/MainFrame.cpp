#include "MainFrame.h"

MainFrame::MainFrame(TaskManager& tm, FinanceManager& fm)
    : wxFrame(nullptr, wxID_ANY, "Helper App", wxDefaultPosition, wxSize(800, 600)),
    taskManager_(tm), financeManager_(fm)
{
    auto* notebook = new wxNotebook(this, wxID_ANY);

    tasksPanel_ = new TasksPanel(notebook, taskManager_);
    financePanel_ = new FinancePanel(notebook, financeManager_);

    notebook->AddPage(tasksPanel_, "Задачи");
    notebook->AddPage(financePanel_, "Финансы");

    CreateStatusBar();
    SetStatusText("Готово");

    auto* fileMenu = new wxMenu();
    fileMenu->Append(wxID_SAVE, "&Сохранить\tCtrl+S");
    fileMenu->Append(wxID_EXIT, "В&ыход\tAlt+F4");

    auto* menuBar = new wxMenuBar();
    menuBar->Append(fileMenu, "&Файл");
    SetMenuBar(menuBar);

    Bind(wxEVT_MENU, [this](wxCommandEvent&) { Close(true); }, wxID_EXIT);

    Centre();
}
#pragma once

#include <wx/wx.h>
#include <wx/notebook.h>
#include "core/TaskManager.h"
#include "core/FinanceManager.h"
#include "ui/tasks/TasksPanel.h"
#include "ui/finance/FinancePanel.h"

class MainFrame : public wxFrame {
public:
    MainFrame(TaskManager& tm, FinanceManager& fm);

private:
    TaskManager& taskManager_;
    FinanceManager& financeManager_;

    TasksPanel* tasksPanel_;
    FinancePanel* financePanel_;
};
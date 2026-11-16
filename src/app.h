#pragma once

#include <wx/wx.h>
#include "core/TaskManager.h"
#include "core/FinanceManager.h"
#include "data/JsonStorage.h"
#include <memory>

class HelperApp : public wxApp {
public:
    virtual bool OnInit() override;
    virtual int OnExit() override;

private:
    TaskManager taskManager_;
    FinanceManager financeManager_;
    std::unique_ptr<IStorage> storage_;
};
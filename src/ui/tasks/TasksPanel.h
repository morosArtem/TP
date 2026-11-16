#pragma once

#include <wx/wx.h>
#include <wx/listctrl.h>
#include "core/TaskManager.h"

class TasksPanel : public wxPanel {
public:
    TasksPanel(wxWindow* parent, TaskManager& manager);
    void RefreshData();

private:
    void OnAdd(wxCommandEvent& event);
    void OnEdit(wxCommandEvent& event);
    void OnDelete(wxCommandEvent& event);
    void OnComplete(wxCommandEvent& event);

    TaskManager& manager_;
    wxListCtrl* list_;
};
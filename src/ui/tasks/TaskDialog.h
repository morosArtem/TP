#pragma once

#include <wx/wx.h>
#include <wx/datectrl.h>
#include "core/models/Task.h"

class TaskDialog : public wxDialog {
public:
    TaskDialog(wxWindow* parent, const wxString& title, const Task& task = Task{ 0, "", "", Date{ 1,1,2026 }, Priority::Medium, false });

    Task GetTask() const;

private:
    void OnOk(wxCommandEvent& event);

    wxTextCtrl* titleCtrl_;
    wxTextCtrl* descCtrl_;
    wxDatePickerCtrl* dateCtrl_;
    wxChoice* priorityChoice_;
    wxCheckBox* completedCheck_;

    Task result_;
};
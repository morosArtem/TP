#include "TaskDialog.h"
#include "ui/common/Convert.h"
#include "core/Validation.h"

TaskDialog::TaskDialog(wxWindow* parent, const wxString& title, const Task& task)
    : wxDialog(parent, wxID_ANY, title, wxDefaultPosition, wxSize(350, 400))
{
    result_ = task;
    auto* sizer = new wxBoxSizer(wxVERTICAL);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Название задачи:"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    titleCtrl_ = new wxTextCtrl(this, wxID_ANY, Convert::ToWx(result_.title));
    sizer->Add(titleCtrl_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Описание:"), 0, wxLEFT | wxRIGHT, 10);
    descCtrl_ = new wxTextCtrl(this, wxID_ANY, Convert::ToWx(result_.description), wxDefaultPosition, wxSize(-1, 60), wxTE_MULTILINE);
    sizer->Add(descCtrl_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Дедлайн:"), 0, wxLEFT | wxRIGHT, 10);
    dateCtrl_ = new wxDatePickerCtrl(this, wxID_ANY, Convert::ToWxDate(result_.deadline), wxDefaultPosition, wxDefaultSize, wxDP_DROPDOWN | wxDP_SHOWCENTURY);
    sizer->Add(dateCtrl_, 0, wxEXPAND | wxALL, 10);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Приоритет:"), 0, wxLEFT | wxRIGHT, 10);
    wxArrayString choices;
    choices.Add("Низкий");
    choices.Add("Средний");
    choices.Add("Высокий");
    priorityChoice_ = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices);
    priorityChoice_->SetSelection(static_cast<int>(result_.priority) - 1);
    sizer->Add(priorityChoice_, 0, wxEXPAND | wxALL, 10);

    completedCheck_ = new wxCheckBox(this, wxID_ANY, "Выполнено");
    completedCheck_->SetValue(result_.completed);
    sizer->Add(completedCheck_, 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);

    auto* btnSizer = CreateStdDialogButtonSizer(wxOK | wxCANCEL);
    sizer->Add(btnSizer, 0, wxEXPAND | wxALL, 10);

    Bind(wxEVT_BUTTON, &TaskDialog::OnOk, this, wxID_OK);
    SetSizerAndFit(sizer);
}

void TaskDialog::OnOk(wxCommandEvent& event) {
    std::string title = Convert::ToStd(titleCtrl_->GetValue());

    std::string err = Validation::validateTaskTitle(title);
    if (!err.empty()) {
        wxMessageBox(Convert::ToWx(err), "Ошибка", wxOK | wxICON_ERROR);
        return;
    }

    result_.title = title;
    result_.description = Convert::ToStd(descCtrl_->GetValue());
    result_.deadline = Convert::ToDate(dateCtrl_->GetValue());
    result_.priority = static_cast<Priority>(priorityChoice_->GetSelection() + 1);
    result_.completed = completedCheck_->GetValue();

    EndModal(wxID_OK);
}

Task TaskDialog::GetTask() const { return result_; }
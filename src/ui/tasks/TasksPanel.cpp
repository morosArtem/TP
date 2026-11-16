#include "TasksPanel.h"
#include "TaskDialog.h"
#include "ui/common/Format.h"

enum { ID_ADD = 2001, ID_EDIT, ID_DELETE, ID_COMPLETE };

TasksPanel::TasksPanel(wxWindow* parent, TaskManager& manager)
    : wxPanel(parent), manager_(manager)
{
    auto* mainSizer = new wxBoxSizer(wxVERTICAL);

    list_ = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
    list_->InsertColumn(0, "Название", wxLIST_FORMAT_LEFT, 200);
    list_->InsertColumn(1, "Дедлайн", wxLIST_FORMAT_LEFT, 100);
    list_->InsertColumn(2, "Приоритет", wxLIST_FORMAT_LEFT, 100);
    list_->InsertColumn(3, "Статус", wxLIST_FORMAT_LEFT, 100);
    mainSizer->Add(list_, 1, wxEXPAND | wxALL, 5);

    auto* btnSizer = new wxBoxSizer(wxHORIZONTAL);
    btnSizer->Add(new wxButton(this, ID_ADD, "Добавить"), 0, wxRIGHT, 5);
    btnSizer->Add(new wxButton(this, ID_EDIT, "Редактировать"), 0, wxRIGHT, 5);
    btnSizer->Add(new wxButton(this, ID_COMPLETE, "Выполнено"), 0, wxRIGHT, 5);
    btnSizer->Add(new wxButton(this, ID_DELETE, "Удалить"), 0);
    mainSizer->Add(btnSizer, 0, wxALIGN_RIGHT | wxALL, 5);

    SetSizer(mainSizer);

    Bind(wxEVT_BUTTON, &TasksPanel::OnAdd, this, ID_ADD);
    Bind(wxEVT_BUTTON, &TasksPanel::OnEdit, this, ID_EDIT);
    Bind(wxEVT_BUTTON, &TasksPanel::OnDelete, this, ID_DELETE);
    Bind(wxEVT_BUTTON, &TasksPanel::OnComplete, this, ID_COMPLETE);

    RefreshData();
}

void TasksPanel::RefreshData() {
    list_->DeleteAllItems();
    auto tasks = manager_.getAllTask();
    long index = 0;

    for (const auto& t : tasks) {
        long item = list_->InsertItem(index++, Convert::ToWx(t.title));
        list_->SetItem(item, 1, Format::FormatDate(t.deadline));

        wxString priorityStr = "Средний";
        if (t.priority == Priority::Low) priorityStr = "Низкий";
        else if (t.priority == Priority::High) priorityStr = "Высокий";
        list_->SetItem(item, 2, priorityStr);

        list_->SetItem(item, 3, t.completed ? "Выполнено" : "В процессе");

        if (t.isOverdue() && !t.completed) {
            list_->SetItemTextColour(item, *wxRED);
        }

        list_->SetItemData(item, t.id);
    }
}

void TasksPanel::OnAdd(wxCommandEvent&) {
    TaskDialog dlg(this, "Новая задача");
    if (dlg.ShowModal() == wxID_OK) {
        manager_.addTask(dlg.GetTask());
        RefreshData();
    }
}

void TasksPanel::OnEdit(wxCommandEvent&) {
    long item = list_->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item != -1) {
        int id = list_->GetItemData(item);
        auto taskOpt = manager_.getTask(id);
        if (taskOpt) {
            TaskDialog dlg(this, "Редактирование", *taskOpt);
            if (dlg.ShowModal() == wxID_OK) {
                manager_.updateTask(dlg.GetTask());
                RefreshData();
            }
        }
    }
}

void TasksPanel::OnDelete(wxCommandEvent&) {
    long item = list_->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item != -1) {
        int id = list_->GetItemData(item);
        manager_.removeTask(id);
        RefreshData();
    }
}

void TasksPanel::OnComplete(wxCommandEvent&) {
    long item = list_->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item != -1) {
        int id = list_->GetItemData(item);
        auto taskOpt = manager_.getTask(id);
        if (taskOpt) {
            Task t = *taskOpt;
            t.completed = true;
            manager_.updateTask(t);
            RefreshData();
        }
    }
}
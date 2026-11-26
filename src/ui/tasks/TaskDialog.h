#pragma once
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Check_Button.H>
#include "models/Task.h"

class TaskDialog : public Fl_Window {
public:
    TaskDialog(const Task& task);
    Task GetTask() const { return result_; }
    bool isSaved_ = false;

private:
    Task result_;
    Fl_Input* titleInput_;
    Fl_Input* descInput_;
    Fl_Input* dateInput_;
    Fl_Choice* priorityChoice_;
    Fl_Check_Button* completedCheck_;

    static void cb_save(Fl_Widget* w, void* data);
    void OnSave();
};
#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include "core/TaskManager.h"

class TasksPanel : public Fl_Group {
public:
    TasksPanel(int x, int y, int w, int h, TaskManager& manager);
    void RefreshData();

    void resize(int x, int y, int w, int h) override;

private:
    TaskManager& manager_;
    Fl_Browser* browser_;

    int widths_[5];

    static void cb_add(Fl_Widget*, void* data);
    static void cb_edit(Fl_Widget*, void* data);
    static void cb_delete(Fl_Widget*, void* data);
    static void cb_complete(Fl_Widget*, void* data);

    int getSelectedId();
};
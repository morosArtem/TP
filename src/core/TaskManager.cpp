#include <algorithm>
#include <stdexcept>

#include "TaskManager.h"
#include "models/DateRange.h" 


int TaskManager::addTask(const Task& task) {
    if (task.title.empty()) {
        throw std::invalid_argument("Task title cannot be empty");
    }

    Task copy = task;
    copy.id = nextTaskId++;
    tasks_.push_back(copy);
    return copy.id;
}

bool TaskManager::updateTask(const Task& task) {
    auto it = std::find_if(tasks_.begin(), tasks_.end(),
        [&task](const Task& t) { return t.id == task.id; });

    if (it == tasks_.end() || task.title.empty()) {
        return false;
    }

    *it = task;
    return true;
}

bool TaskManager::removeTask(int id) {
    auto it = std::remove_if(tasks_.begin(), tasks_.end(),
        [id](const Task& t) { return t.id == id; });

    if (it == tasks_.end()) {
        return false;
    }

    tasks_.erase(it, tasks_.end());
    return true;
}

std::optional<Task> TaskManager::getTask(int id) const {
    auto it = std::find_if(tasks_.begin(), tasks_.end(),
        [id](const Task& t) { return t.id == id; });

    if (it == tasks_.end()) {
        return std::nullopt;
    }
    return *it;
}

std::vector<Task> TaskManager::getAllTask() const {
    return tasks_;
}

std::vector<Task> TaskManager::filterByCompleted(bool completed) const {
    std::vector<Task> result;
    for (const auto& task : tasks_) {
        if (task.completed == completed) {
            result.push_back(task);
        }
    }
    return result;
}

std::vector<Task> TaskManager::filterByPriority(Priority priority) const {
    std::vector<Task> result;
    for (const auto& task : tasks_) {
        if (task.priority == priority) {
            result.push_back(task);
        }
    }
    return result;
}

std::vector<Task> TaskManager::getOverdue(const Date& today) const {
    std::vector<Task> result;
    for (const auto& task : tasks_) {
        if (task.isOverdue(today)) {
            result.push_back(task);
        }
    }
    return result;
}

std::vector<Task> TaskManager::getOverdue() const {
    return getOverdue(Task::currentDate());
}

std::vector<Task> TaskManager::getTasksDueToday() const {
    std::vector<Task> result;
    Date today = Task::currentDate(); // Получаем сегодняшнюю дату

    for (const auto& task : tasks_) {
        // Если задача не выполнена и её дедлайн совпадает с сегодняшним днем
        if (!task.completed &&
            task.deadline.day == today.day &&
            task.deadline.month == today.month &&
            task.deadline.year == today.year) {
            result.push_back(task);
        }
    }
    return result;
}

std::vector<Task> TaskManager::getSortedByDeadline() const {
    std::vector<Task> result = tasks_;

    std::sort(result.begin(), result.end(),
        [](const Task& a, const Task& b) {
            return a.deadline < b.deadline;
        });

    return result;
}

std::vector<Task> TaskManager::getSortedByPriority() const {
    std::vector<Task> result = tasks_;

    std::sort(result.begin(), result.end(),
        [](const Task& a, const Task& b) {
            return static_cast<int>(a.priority) > static_cast<int>(b.priority);
        });

    return result;
}
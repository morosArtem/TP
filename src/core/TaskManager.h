#pragma once

#include <optional>
#include <vector>

#include "models/Task.h"


using namespace std;

class TaskManager {

	private:

		vector<Task>tasks_;
		int nextTaskId = 1;


	public:
		//CRUD
		int addTask(const Task& task);
		bool updateTask(const Task& task);
		bool removeTask(int id);

		optional<Task> getTask(int id) const;
		vector<Task> getAllTask() const;

		//Фильтры
		vector<Task> filterByCompleted(bool completed) const;
		vector<Task> filterByPriority(Priority priority) const;
		vector<Task> getOverdue() const;
		vector<Task> getOverdue(const Date& today) const;

		std::vector<Task> getTasksDueToday() const;

		//Сортировка
		vector<Task> getSortedByDeadline() const;
		vector<Task> getSortedByPriority() const;
};
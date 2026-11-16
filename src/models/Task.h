#pragma once 

#include "Date.h"
#include "DateRange.h"
#include <string>

using namespace std;

enum class Priority : int {

	Low = 1,
	Medium = 2,
	High = 3
};

struct Task {

	int id;
	string title;
	string description;
	Date deadline;
	Priority priority;
	bool completed;
	
};

static Date currentDate() {

	time_t t = time(nullptr);
	tm* local = localtime(&t);

	return {
		
		local->tm_mday,
		local->tm_mon + 1,
		local->tm_year + 1900

	}
}

bool isOverdue(const Date& today) const {

	if (completed) return false;
	return deadline < today;

}

bool isOverdue() const {

	return isOverdue(currentDate());
}
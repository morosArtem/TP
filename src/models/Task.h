#pragma once 
#define _CRT_SECURE_NO_WARNINGS

#include <string>
#include <ctime>

#include "Date.h"
#include "DateRange.h"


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



	static Date currentDate() {
		time_t t = time(nullptr);

		struct tm local_tm; // Создаем структуру для времени
		localtime_s(&local_tm, &t); // Безопасная функция Windows

		return {
			local_tm.tm_mday,
			local_tm.tm_mon + 1, // tm_mon от 0 до 11
			local_tm.tm_year + 1900 // tm_year от 1900
		};
	}

	bool isOverdue(const Date& today) const {

		if (completed) return false;
		return deadline < today;

	}

	bool isOverdue() const {

		return isOverdue(currentDate());
	}
};
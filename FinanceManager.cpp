#include "FinanceManager.h"

namespace {
	int dateToInt(const Date& date) {
		return date.year * 10000 + date.month * 100 + date.day; // для срвнения (YYYYMMDD)
	}

	bool inRange(const Date& date, const Date& from, const Date& to) {
		const int validation = dateToInt(date);
		const int low = dateToInt(from);
		const int hight = dateToInt(to);
		return validation >= low && validation <= hight;
	}

	bool sameMonth(const Date& a, const Date& b) {
		return a.year == b.year && a.month ==b.month;
	}

	const
}
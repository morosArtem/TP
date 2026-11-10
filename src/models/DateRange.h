#pragma once

#include "Date.h"

inline bool operator<(const Date& a, const Date& b) {
	if (a.year != b.year) return a.year < b.year;
	if (a.month != b.month) return a.month < b.month;
	return a.day < b.day;
}

inline bool operator <= (const Date& a, const Date& b) { return a < b || (a.year == b.year && 
	a.month == b.month && a.day == b.day); }
inline bool operator>(const Date& a, const Date& b) { return b<a; }
inline bool operator>=(const Date& a, const Date& b) { return b <= a; }
inline bool operator==(const Date& a, const Date& b) { return a.year == b.year && a.month == b.month && a.day == b.day; }

struct DateRange {
	Date from;
	Date to;

	bool contains(const Date& d) const {
		return d >= from && d <= to;
	}
};
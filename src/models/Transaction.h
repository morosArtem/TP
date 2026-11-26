#pragma once

#include <string>
#include "Date.h"


struct Transaction {
	int id;
	double amount;
	int categoryId;
	Date date;
	std::string type;
};
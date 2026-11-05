#pragma once

#include "Date.h"
#include <string>

struct Transaction
{
	int id;
	double amount;
	int categoryId;
	Date date;
	std::string type;
};
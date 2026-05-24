#ifndef EXPENSE_H
#define EXPENSE_H

#include <vector>
#include "ExpenseItem.h"

class Expense {
public:
    std::vector<ExpenseItem> items;
};

#endif
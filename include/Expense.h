#ifndef EXPENSE_H
#define EXPENSE_H

#include <vector>
#include "ExpenseItem.h"
#include "PaymentContribution.h"

class Expense {
public:
    std::vector<ExpenseItem> items;

    std::vector<PaymentContribution> contributions;
};

#endif
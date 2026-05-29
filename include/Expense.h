#ifndef EXPENSE_H
#define EXPENSE_H

#include <vector>
#include "ExpenseItem.h"
#include "PaymentContribution.h"
#include "Settlement.h"
#include "Refund.h"

class Expense {
public:
    std::vector<ExpenseItem> items;

    std::vector<PaymentContribution> contributions;

    std::vector<Settlement> settlements;

    std::vector<Refund> refunds;
};

#endif
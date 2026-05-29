#ifndef EXPENSE_CALCULATOR_H
#define EXPENSE_CALCULATOR_H

#include <vector>
#include "Expense.h"
#include "Balance.h"

class ExpenseCalculator {
public:
    std::vector<Balance> calculate(const Expense& expense);

private:
    void validateExpense(
        const Expense& expense
    );
};

#endif
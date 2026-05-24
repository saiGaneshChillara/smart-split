#include "ExpenseCalculator.h"
#include <iostream>

int main() {
    ExpenseItem vegStarter;

    vegStarter.title = "Veg Starter";
    vegStarter.amountInPaise = 20000;

    vegStarter.participants = {"A", "B"};

    Expense expense;

    expense.items.push_back(vegStarter);

    ExpenseCalculator calculator;

    auto balances = calculator.calculate(expense);

    for (const auto& balance: balances) {
        std::cout 
            << balance.userId
            << " owes "
            << balance.amountInPaise / 100.0
            << "\n";
    }

    return 0;
}
#include "ExpenseCalculator.h"
#include "SettlementCalculator.h"
#include <iostream>

int main() {
    ExpenseItem vegStarter;

    vegStarter.title = "Veg Starter";
    vegStarter.amountInPaise = 20000;

    vegStarter.participants = {"A", "B"};

    ExpenseItem chickenStarter;

    chickenStarter.title = "Chicken wings";
    chickenStarter.amountInPaise = 30000;

    chickenStarter.participants = {"C", "D"};

    ExpenseItem sharedCharges;

    sharedCharges.title = "Main course Water and GST";
    sharedCharges.participants = { "A", "B", "C", "D" };
    sharedCharges.amountInPaise = 40000;

    PaymentContribution payment;

    payment.userId = "A";
    payment.amountPaidInPaise = 90000;

    Expense expense;

    expense.items.push_back(vegStarter);
    expense.items.push_back(chickenStarter);
    expense.items.push_back(sharedCharges);
    
    expense.contributions.push_back(payment);

    ExpenseCalculator calculator;

    auto balances = calculator.calculate(expense);

    for (const auto& balance: balances) {
        std::cout 
            << balance.userId
            << " : "
            << balance.amountInPaise / 100.0
            << "\n";
    }

    SettlementCalculator settlementCalculator;

    auto settlements = settlementCalculator.simplify(balances);

    for (const auto& settlement: settlements) {
        std::cout 
            << settlement.fromUser
            << " pays "
            << settlement.toUser
            << " : "
            << settlement.amountInPaise / 100.0
            << "\n";
    }

    return 0;
}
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

    PaymentContribution payment1;

    payment1.userId = "A";
    payment1.amountPaidInPaise = 50000;

    PaymentContribution payment2;

    payment2.userId = "B";
    payment2.amountPaidInPaise = 40000;

    Expense expense;

    expense.items.push_back(vegStarter);
    expense.items.push_back(chickenStarter);
    expense.items.push_back(sharedCharges);
    
    expense.contributions.push_back(payment1);
    expense.contributions.push_back(payment2);

    Settlement st;
    st.fromUser = "C";
    st.toUser = "A";
    st.amountInPaise = 20000;

    expense.settlements.push_back(st);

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
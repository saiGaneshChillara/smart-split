#include "ExpenseCalculator.h"
#include "SettlementCalculator.h"
#include "Refund.h"
#include "PaymentContribution.h"
#include "Expense.h"
#include "ValidationException.h"
#include <iostream>

int main() {
    ExpenseItem tripBooking;

    tripBooking.title = "Trip Booking";
    tripBooking.amountInPaise = 400000;
    tripBooking.participants = { "A", "B", "C", "D" };

    PaymentContribution payment;

    payment.userId = "A";
    payment.amountPaidInPaise = 390000;

    Refund refund;

    refund.refundedToUser = "A";
    refund.amountInPaise = 320000;
    refund.participants = { "A", "B", "C", "D" };

    Expense expense;

    expense.items.push_back(tripBooking);
    expense.contributions.push_back(payment);
    expense.refunds.push_back(refund);

    ExpenseCalculator calculator;

    try {
        auto balances = calculator.calculate(expense);
        
        std::cout << "BALANCES\n\n";

        for (const auto& balance: balances) {
            std::cout 
                << balance.userId 
                << " : " 
                << balance.amountInPaise / 100.0 
                << std::endl;
        }

        SettlementCalculator settlementCalculator;

        auto settlements = settlementCalculator.simplify(balances);

        std::cout << "SETTLEMENTS\n";

        for (const auto& settlement : settlements) {
            std::cout
                << settlement.fromUser
                << " pays "
                << settlement.toUser
                << " : "
                << settlement.amountInPaise / 100.0
                << std::endl;
        }
    } catch (const ValidationException& ex) {
        std::cout
        << "Validation Error: "
        << ex.what()
        << std::endl;
    }

    // auto balances = calculator.calculate(expense);
    return 0;
}
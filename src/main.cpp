#include "ExpenseCalculator.h"
#include "SettlementCalculator.h"
#include "Refund.h"
#include "PaymentContribution.h"
#include "Expense.h"
#include "ValidationException.h"
#include "SplitType.h"

#include <iostream>

int main() {
    try {
        // eqal split
        ExpenseItem water;

        water.title = "Water";
        water.amountInPaise = 4000;
        water.splitType = SplitType::EQUAL;

        ItemParticipant w1;
        w1.userId = "A";

        ItemParticipant w2;
        w2.userId = "B";

        ItemParticipant w3;
        w3.userId = "C";

        ItemParticipant w4;
        w4.userId = "D";

        water.participants = { w1, w2, w3, w4 };

        // exact Split
        ExpenseItem dinner;

        dinner.title = "Dinner";
        dinner.amountInPaise = 10000;
        dinner.splitType = SplitType::EXACT;

        ItemParticipant d1;
        d1.userId = "A";
        d1.exactAmountInPaise = 7000;

        ItemParticipant d2;
        d2.userId = "B";
        d2.exactAmountInPaise = 3000;

        dinner.participants = { d1, d2 };

        // percentage split
        ExpenseItem dessert;
        dessert.title = "Dessert";
        dessert.amountInPaise = 5000;

        dessert.splitType = SplitType::PERCENTAGE;

        ItemParticipant ds1;
        ds1.userId = "C";
        ds1.percentage = 70;

        ItemParticipant ds2;
        ds2.userId = "D";
        ds2.percentage = 30;

        dessert.participants = { ds1, ds2 };

        // payments
        PaymentContribution payment1;

        payment1.userId = "A";
        payment1.amountPaidInPaise = 12000;

        PaymentContribution payment2;
        payment2.userId = "B";
        payment2.amountPaidInPaise = 7000;

        // refund
        Refund refund;
        refund.refundedToUser = "A";
        refund.amountInPaise = 2000;
        refund.participants = { "A", "B", "C", "D" };

        // partial settlement
        Settlement settlement;
        settlement.fromUser = "C";
        settlement.toUser = "A";
        settlement.amountInPaise = 500;

        Expense expense;

        expense.items.push_back(water);
        expense.items.push_back(dinner);
        expense.items.push_back(dessert);

        expense.contributions.push_back(payment1);
        expense.contributions.push_back(payment2);

        expense.refunds.push_back(refund);

        expense.settlements.push_back(settlement);

        ExpenseCalculator calculator;

        auto balances = calculator.calculate(expense);

        std::cout << "\nBALANACES\n\n";

        for (const auto& balance : balances) {
            std::cout << balance.userId
                      << " : "
                      << balance.amountInPaise / 100.0
                      << std::endl;
        }

        SettlementCalculator settlementCalculator;

        auto settlements = settlementCalculator.simplify(balances);

        std::cout << "\nSETTLMENTS\n";

        for (const auto& s : settlements) {
            std::cout << s.fromUser
                      << " pays "
                      << s.toUser
                      << " : "
                      << s.amountInPaise / 100.0
                      << std::endl;
        }
    } catch (const ValidationException& ex) {
        std::cout << "Validation error: "
                  << ex.what()
                  << std::endl;
    }
    return 0;
}
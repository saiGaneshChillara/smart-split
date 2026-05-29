#include <iostream>
#include "ExpenseCalculator.h"
#include "ValidationException.h"

#include <unordered_map>

void ExpenseCalculator::validateExpense(
    const Expense& expense
) {
    long long toalExpenseAmount = 0;

    for (const auto& item : expense.items) {
        toalExpenseAmount += item.amountInPaise;
    }

    long long totalContributionAmount = 0;

    for (const auto& contribution : expense.contributions) {
        totalContributionAmount += contribution.amountPaidInPaise;
    }

    if (totalContributionAmount != toalExpenseAmount) {
        throw ValidationException(
            "Total contributions is " + std::to_string(totalContributionAmount / 100.0) 
            + " but total expense is " + std::to_string(toalExpenseAmount / 100.0)
        );
    }
}

std::vector<Balance> ExpenseCalculator::calculate( 
    const Expense& expense
) {
    validateExpense(expense);

    std::unordered_map<std::string, long long> balanacesMap;

    for (const auto& item: expense.items) {
        long long splitAmount = item.amountInPaise / item.participants.size();

        for (const auto& participant : item.participants) {
            balanacesMap[participant] -= splitAmount;
        }
    }

    for (const auto& contribution : expense.contributions) {
        balanacesMap[contribution.userId] += contribution.amountPaidInPaise;
    }

    for (const auto& settlement : expense.settlements) {
        balanacesMap[settlement.fromUser] += settlement.amountInPaise;
        balanacesMap[settlement.toUser] -= settlement.amountInPaise;
    }

    for (const auto& refund: expense.refunds) {
        long long splitAmount = refund.amountInPaise / refund.participants.size();

        balanacesMap[refund.refundedToUser] -= refund.amountInPaise;

        for (const auto& participant : refund.participants) {
            balanacesMap[participant] += splitAmount;
        }
    }

    std::vector<Balance> balances;

    for (const auto& entry : balanacesMap) {
        Balance balance;

        balance.userId = entry.first;
        balance.amountInPaise = entry.second;

        balances.push_back(balance);
    }

    return balances;
}

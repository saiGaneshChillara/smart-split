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

        // Equal split validation
        if (item.splitType == SplitType::EQUAL) {
            if (item.participants.empty()) {
                throw ValidationException("Can't have zero participants");
            }
        }
        // Exact split validation
        else if (item.splitType == SplitType::EXACT) {
            long long exactTotal = 0;

            for (const auto& participant: item.participants) {
                exactTotal += participant.exactAmountInPaise;
            }

            if (exactTotal != item.amountInPaise) {
                throw ValidationException("Exact split total mismatch");
            }
        }
        // Percentage split validation
        else if (item.splitType == SplitType::PERCENTAGE) {
            double percentageTotal = 0;

            for (const auto& participant : item.participants) {
                percentageTotal += participant.percentage;
            }

            if (percentageTotal < 99.99 || percentageTotal > 100.01) {
                throw ValidationException("Percentage split total mismatch");
            }
        }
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
        // Equal split
        if (item.splitType == SplitType::EQUAL) {
            long long splitAmount = item.amountInPaise / item.participants.size();

            for (const auto& participant : item.participants) {
                balanacesMap[participant.userId] -= splitAmount;
            }
        }
        // exact split
        else if (item.splitType == SplitType::EXACT) {
            for (const auto& participant : item.participants) {
                balanacesMap[participant.userId] -= participant.exactAmountInPaise;
            }
        }
        // percentage split
        else if (item.splitType == SplitType::PERCENTAGE) {
            for (const auto& participant : item.participants) {
                long long amount = item.amountInPaise * participant.percentage / 100.0;

                balanacesMap[participant.userId] -= amount;
            }
        }
    }

    // apply contributions
    for (const auto& contribution : expense.contributions) {
        balanacesMap[contribution.userId] += contribution.amountPaidInPaise;
    }

    // apply settlements
    for (const auto& settlement : expense.settlements) {
        balanacesMap[settlement.fromUser] += settlement.amountInPaise;
        balanacesMap[settlement.toUser] -= settlement.amountInPaise;
    }

    // apply refunds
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

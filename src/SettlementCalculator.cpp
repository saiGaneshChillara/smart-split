#include "SettlementCalculator.h"

#include <vector>

std::vector<Settlement>
SettlementCalculator::simplify (
    const std::vector<Balance>& balances
) {
    std::vector<Balance> creditors;
    std::vector<Balance> debtors;

    for (auto balance: balances) {
        if (balance.amountInPaise > 0) {
            creditors.push_back(balance);
        } else if (balance.amountInPaise < 0) {
            balance.amountInPaise = -balance.amountInPaise;
            debtors.push_back(balance);
        }
    }

    std::vector<Settlement> settlements;

    int creditorIndex = 0;
    int debitorIndex = 0;

    while (
        creditorIndex < creditors.size() &&
        debitorIndex < debtors.size()
    ) {
        auto& creditor = creditors[creditorIndex];
        auto& debitor = debtors[debitorIndex];

        long long settledAmount = std::min(
            creditor.amountInPaise,
            debitor.amountInPaise
        );

        Settlement settlement;

        settlement.fromUser = debitor.userId;
        settlement.toUser = creditor.userId;
        settlement.amountInPaise = settledAmount;

        settlements.push_back(settlement);

        creditor.amountInPaise -= settledAmount;
        debitor.amountInPaise -= settledAmount;

        if (creditor.amountInPaise == 0) {
            creditorIndex++;
        }

        if (debitor.amountInPaise == 0) {
            debitorIndex++;
        }
    }

    return settlements;
}

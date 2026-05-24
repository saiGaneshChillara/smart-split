#ifndef SETTLEMENT_CALCULATOR_H
#define SETTLEMENT_CALCULATOR_H

#include <vector>

#include "Balance.h"
#include "Settlement.h"

class SettlementCalculator {
public:
    std::vector<Settlement> simplify (
        const std::vector<Balance>& balances
    );
};

#endif
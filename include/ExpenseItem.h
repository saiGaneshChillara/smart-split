#ifndef EXPENSE_ITEM_H
#define EXPENSE_ITEM_H

#include <string>
#include <vector>

#include "ItemParticipant.h"
#include "SplitType.h"

class ExpenseItem {
public:
    std::string title;

    long long amountInPaise;

    SplitType splitType = SplitType::EQUAL;

    std::vector<ItemParticipant> participants;
};

#endif
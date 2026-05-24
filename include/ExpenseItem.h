#ifndef EXPENSE_ITEM_H
#define EXPENSE_ITEM_H

#include <string>
#include <vector>

class ExpenseItem {
public:
    std::string title;

    long long amountInPaise;

    std::vector<std::string> participants;
};

#endif
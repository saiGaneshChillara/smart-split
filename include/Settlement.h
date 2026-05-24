#ifndef SETTLEMENT_H
#define SETTLEMENT_H

#include <string>

class Settlement {
public:
    std::string fromUser;
    std::string toUser;

    long long amountInPaise;
};

#endif
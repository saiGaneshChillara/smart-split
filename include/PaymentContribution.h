#ifndef PAYMENT_CONTRIBUTION_H
#define PAYMENT_CONTRIBUTION_H

#include <string>

class PaymentContribution {
public:
    std::string userId;

    long long amountPaidInPaise;
};

#endif
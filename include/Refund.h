#ifndef REFUND_H
#define REFUND_H

#include<vector>
#include<string>

class Refund {
public:
    std::string refundedToUser;
    long long amountInPaise;
    std::vector<std::string> participants;
};

#endif
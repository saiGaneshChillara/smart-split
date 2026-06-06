#ifndef ITEM_PARTICIPANT_H
#define ITEM_PARTICIPANT_H

#include <string>

class ItemParticipant {
public:
    std::string userId;

    long long exactAmountInPaise = 0;

    double percentage = 0;
};

#endif
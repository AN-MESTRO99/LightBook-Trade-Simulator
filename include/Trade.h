#ifndef TRADE_H
#define TRADE_H

#include<cstdint>

struct Trade{
    uint64_t tradeId;

    uint64_t buyOrderId;
    uint64_t sellOrderId;

    int64_t price;
    uint64_t quantity;


    //just to know, which trade took first
    uint64_t executionSequence;
};





#endif
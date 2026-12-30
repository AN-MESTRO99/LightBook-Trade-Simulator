#ifndef MATCHINGENGINE_H
#define MATCHINGENGINE_H

#include "Orderbook.h"
#include "Trade.h"


#include<cstdint>
#include<vector>

class MatchingEngine{
    private:
        OrderBook& book;
        uint64_t nextTradeId;

    public:
        explicit MatchingEngine(OrderBook& book);

         // Submit a limit order and return all generated trades
        std::vector<Trade> submitLimitOrder(const Order& incomingOrder);

};


#endif

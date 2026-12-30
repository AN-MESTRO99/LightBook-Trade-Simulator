#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"

#include<cstdint>
#include<map>
#include<unordered_map>
#include<list>
#include<functional>
#include<optional>   

class MatchingEngine;

class OrderBook{
    
    private:
        friend class MatchingEngine;

        using Price = int64_t;
        using OrderList = std::list<Order>;

        // Orders with the same price grouped together in a list
        struct PriceLevel{
            OrderList orders;
            uint64_t totalQuantity = 0;
        };

        // Buy side: highest price first
        using BidLevels = std::map<Price, PriceLevel, std::greater<Price>>;

        // Sell side: lowest price first
        using AskLevels = std::map<Price, PriceLevel, std::less<Price>>;

        BidLevels bids;
        AskLevels asks;

        // Stores the location of each order
        struct OrderLocation{
            Side side;
            Price price;
            OrderList::iterator position;
        };

        std::unordered_map<uint64_t, OrderLocation> OrderIndex;

    public:

        bool addOrder(const Order &order) ;

        bool removeOrder(const uint64_t OrderId) ;

        std::optional<int64_t> BestBid() const;
        std::optional<int64_t> BestAsk() const;

        void display() const;


};





#endif
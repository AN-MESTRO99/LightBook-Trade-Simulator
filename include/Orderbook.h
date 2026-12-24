#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"

using namespace std;
#include<cstdint>
#include<map>
#include<unordered_map>
#include<list>
#include<functional>
//#include<optional>  //need to switch from gcc 6.3.0 to gcc 8 


class OrderBook{
    private:
        using Price = int64_t;
        using OrderList = list<Order>;

        // Orders with the same price grouped together in a list
        struct PriceLevel{
            OrderList orders;
            uint64_t totalQuantity = 0;
        };

        // Buy side: highest price first
        using BidLevels = map<Price, PriceLevel, greater<Price>>;

        // Sell side: lowest price first
        using AskLevels = map<Price, PriceLevel, less<Price>>;

        BidLevels bids;
        AskLevels asks;

        // Stores the location of each order
        struct OrderLocation{
            Side side;
            Price price;
            OrderList::iterator position;
        };

        unordered_map<uint64_t, OrderLocation> OrderIndex;

    public:


};





#endif
#include "../include/Orderbook.h"

using namespace std;
#include <iostream>
#include <iomanip>
#include <iterator>
#include <stdexcept>


// Add an order
bool OrderBook::addOrder(const Order &order){
    const uint64_t id = order.getOrderID();
    const int64_t price = order.getPrice();
    const uint64_t quantity = order.getRemainingQuantity();

    if(quantity==0 || OrderIndex.find(id)!=OrderIndex.end()){
        return false;
    }

    if(order.getSide()==Side::BUY){
        auto levelIt = bids.try_emplace(price).first;
        PriceLevel &level = levelIt->second;

        level.orders.push_back(order);
        level.totalQuantity += quantity;

        auto orderIt = prev(level.orders.end());
        
        try{
            auto result = OrderIndex.emplace(
                id,
                OrderLocation{Side::BUY, price, orderIt}
            );

            if(!result.second){
                level.totalQuantity -= quantity;
                level.orders.erase(orderIt);
                
                if(level.orders.empty()){
                    bids.erase(levelIt);
                }

                return false;
            }
        }

        catch(...){
            level.totalQuantity -= quantity;
                level.orders.erase(orderIt);
                
                if(level.orders.empty()){
                    bids.erase(levelIt);
                }
           throw;
        }

        return true;
    }

    else if(order.getSide()==Side::SELL){
        auto levelIt = asks.try_emplace(price).first;
        PriceLevel &level = levelIt->second;

        level.orders.push_back(order);
        level.totalQuantity += quantity;

        auto orderIt = prev(level.orders.end());
        
        try{
            auto result = OrderIndex.emplace(
                id,
                OrderLocation{Side::SELL, price, orderIt}
            );

            if(!result.second){
                level.totalQuantity -= quantity;
                level.orders.erase(orderIt);
                
                if(level.orders.empty()){
                    asks.erase(levelIt);
                }

                return false;
            }
        }

        catch(...){
            level.totalQuantity -= quantity;
                level.orders.erase(orderIt);
                
                if(level.orders.empty()){
                    asks.erase(levelIt);
                }
           throw;
        }

        return true;
    }

    return false;

}
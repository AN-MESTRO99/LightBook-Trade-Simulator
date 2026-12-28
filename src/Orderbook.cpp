#include "../include/Orderbook.h"

using namespace std;
#include <iostream>
#include <iomanip>
#include <iterator>
#include <stdexcept>

// Helper function to display prices in currency format
namespace {

void printPrice(int64_t price) {
    std::cout << price / 100 << '.'
              << std::setw(2)
              << std::setfill('0')
              << price % 100
              << std::setfill(' ');
}

}


bool OrderBook::addOrder(const Order &order){
    const uint64_t id = order.getOrderID();
    const int64_t price = order.getPrice();
    const uint64_t quantity = order.getRemainingQuantity();

    // Reject invalid or already registered orders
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

            if(!result.second){//not actually required, just a habitual check for return value of emplace
                level.totalQuantity -= quantity;
                level.orders.erase(orderIt);
                
                if(level.orders.empty()){
                    bids.erase(levelIt);
                }

                return false;
            }
        }

        catch(...){ //especially for runtime or any other errors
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

            if(!result.second){//not actually required, just a habitual check for return value of emplace
                level.totalQuantity -= quantity;
                level.orders.erase(orderIt);
                
                if(level.orders.empty()){
                    asks.erase(levelIt);
                }

                return false;
            }
        }

        catch(...){//especially for runtime or any other errors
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

bool OrderBook::removeOrder(uint64_t orderID){
    auto indexIt = OrderIndex.find(orderID);

    // Order doesn't exist
    if(indexIt == OrderIndex.end()){
        return false;
    }

    OrderLocation location = indexIt->second;

    if(location.side == Side::BUY){
        auto levelIt = bids.find(location.price);

        if(levelIt == bids.end()){
            throw logic_error("Bid price level missing");
        }
        
        PriceLevel& priceLevelIt = levelIt->second;

        uint64_t quantity = location.position->getRemainingQuantity();
        
        priceLevelIt.totalQuantity -= quantity;
        priceLevelIt.orders.erase(location.position);

        // Delete empty price level
        if(priceLevelIt.orders.empty()){
            bids.erase(levelIt);
        }
    }

    else{
        auto levelIt = asks.find(location.price);

        if(levelIt == asks.end()){
            throw logic_error("Ask price level missing");
        }
        
        PriceLevel& priceLevelIt = levelIt->second;

        uint64_t quantity = location.position->getRemainingQuantity();
        
        priceLevelIt.totalQuantity -= quantity;
        priceLevelIt.orders.erase(location.position);

        // Delete empty price level
        if(priceLevelIt.orders.empty()){
            asks.erase(levelIt);
        }
    }

    OrderIndex.erase(indexIt);

    return true;
}

// Get the highest bid
optional<int64_t> OrderBook::BestBid() const{

        if(bids.empty()) return nullopt;

    return bids.begin()->first;
}


// Get the lowest ask
optional<int64_t> OrderBook::BestAsk() const{

        if(asks.empty()) return nullopt;

    return asks.begin()->first;
}


// Display the order book
void OrderBook::display() const {

    auto printSide = [](const auto& levels,
                        const char* heading) {

        std::cout << "\n" << heading << "\n";
        std::cout << "-------------------------\n";

        if (levels.empty()) {
            std::cout << "Empty\n";
            return;
        }

        for (const auto& [price, level] : levels) {

            std::cout << "Price: ";
            printPrice(price);

            std::cout << " | Total Quantity: "
                      << level.totalQuantity << '\n';

            for (const auto& order : level.orders) {

                std::cout << "    Order ID: "
                          << order.getOrderID()
                          << " | Remaining: "
                          << order.getRemainingQuantity()
                          << " | Time: "
                          << order.getTimestamp()
                          << '\n';
            }
        }
    };

    printSide(bids, "BUY ORDERS (BIDS)");
    printSide(asks, "SELL ORDERS (ASKS)");
}
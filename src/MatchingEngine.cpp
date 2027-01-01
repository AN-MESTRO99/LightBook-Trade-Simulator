#include "MatchingEngine.h"

using namespace std;
#include <algorithm>
#include <stdexcept>

MatchingEngine::MatchingEngine(OrderBook& orderBook) : book(orderBook){

};

vector<Trade> MatchingEngine::submitLimitOrder(const Order& incomingOrder){

    // Reject duplicate order IDs before execution
    if(book.OrderIndex.find(incomingOrder.getOrderID()) != book.OrderIndex.end()){
        throw invalid_argument("Duplicate order ID found");
    }

    //check remaining quantity
    if(incomingOrder.getRemainingQuantity()== 0){
        throw invalid_argument("Cannot submit a fully filled order");
    }

    //check side
    if(incomingOrder.getSide()==Side::BUY && incomingOrder.getSide()==Side::SELL){
        throw invalid_argument("Invalid order side");
    }

}
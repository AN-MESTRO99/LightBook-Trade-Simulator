#include "../include/Order.h"

#include<iostream>
#include <stdexcept>
using namespace std;

Order::Order(
    uint64_t id,
    Side orderSide,
    int64_t orderPrice,
    uint64_t quantity,
    uint64_t arrivalTime): orderId(id), side(orderSide), price(orderPrice), originalQuantity(quantity), remainingQuantity(quantity), timestamp(arrivalTime)
        {
            if(id==0 || orderPrice <=0 || quantity==0){
                //cout<<"Invalid order parameters\n.";
                throw invalid_argument("id, price & quantity must have a positive value.\n");
            }

    }

    uint64_t Order::getOrderID() const{
        return orderId;
    }
    Side Order::getSide() const{
        return side;
    }
     int64_t Order::getPrice() const{
        return price;
    }
     uint64_t Order::getOriginalQuantity() const{
        return originalQuantity;
    }
    uint64_t Order::getRemainingQuantity() const{
        return remainingQuantity;
    }
    uint64_t Order::getTimestamp() const{
        return timestamp;
    }

    void Order::fill(uint64_t executedQuantity){
        if(executedQuantity==0 || executedQuantity > remainingQuantity){
            throw invalid_argument("Please enter a valid executable quantity.\n");
        }

        remainingQuantity -= executedQuantity;
    }

    void Order::display() const{
        cout << "Order ID: " << orderId << '\n';

        cout << "Side: "
                << (side == Side::BUY ? "BUY" : "SELL")
                << '\n';

        // Throughout the project, we'd be using a precision of 100, eg.100.25 will be represented as 10025 to avoid float imprecision.
        cout << "Price: " << price / 100
                << "." << (price % 100 < 10 ? "0" : "")
                << price % 100 << '\n';

        cout << "Original Quantity: "
                << originalQuantity << '\n';

        cout << "Remaining Quantity: "
                << remainingQuantity << '\n';

        cout << "Timestamp: " << timestamp << '\n';
    }







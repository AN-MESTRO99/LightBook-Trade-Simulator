#ifndef ORDER_H
#define ORDER_H

#include<cstdint>

enum class Side{
    BUY,
    SELL
};

class Order
{
private:
   std::uint64_t orderId;
   Side side;
   int64_t price;
   std::uint64_t originalQuantity;
   std::uint64_t remainingQuantity;
   std::uint64_t timestamp;

public:
// Constructor  
Order(
       std::uint64_t id,
        Side orderSide,
        int64_t orderPrice,
        std::uint64_t quantity,
        std::uint64_t arrivalTime
  );

// Getter functions
    std::uint64_t getOrderID() const;
    Side getSide() const;
    std::int64_t getPrice() const;
    std::uint64_t getOriginalQuantity() const;
    std::uint64_t getRemainingQuantity() const;
    std::uint64_t getTimestamp() const;

 // Order execution
    void fill(std::uint64_t executedQuantity);

// Display order information
    void display() const;
    
};

#endif



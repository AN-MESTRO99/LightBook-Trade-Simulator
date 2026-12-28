#include <iostream>
#include "../include/Orderbook.h"

int main(){
     try {
        OrderBook book;

        std::cout<< std::boolalpha;

        //Insert BUY orders
        std::cout << "Adding BUY orders:\n";

        std::cout<< book.addOrder(Order(1001, Side::BUY, 10500, 200, 1))<<"\n";
        std::cout<< book.addOrder(Order(1002, Side::BUY, 10500, 150, 2))<<"\n";
        std::cout<< book.addOrder(Order(1003, Side::BUY, 10400, 100, 3))<<"\n";

        
        //Insert SELL orders
        std::cout << "\nAdding SELL orders:\n";

        std::cout<< book.addOrder(Order(2001, Side::SELL, 10600, 100, 4))<<"\n";
        std::cout<< book.addOrder(Order(2002, Side::SELL, 10700, 250, 5))<<"\n";


        // Test duplicate order ID
        std::cout << "\nDuplicate order test:\n";

        std::cout<< book.addOrder(Order(1001, Side::BUY, 10800, 175, 6))<<"\n";

        
        //Display the OrderBook
        book.display();


        // Display best prices
        std::cout << "\nBEST PRICES\n";

        auto bid = book.BestBid();
        auto ask = book.BestAsk();

        if (bid)
            std::cout << "Best Bid: " << *bid << '\n';
        else
            std::cout << "No bids available\n";

        if (ask)
            std::cout << "Best Ask: " << *ask << '\n';
        else
            std::cout << "No asks available\n";


        //Cancelling an order

        std::cout<< book.removeOrder(1001)<<"\n";

        book.display();

       
       






    }

    catch (const std::exception& e) {

        std::cerr << "Error: " << e.what() << '\n';
    } 


    return 0;

}





#include <iostream>
#include "../include/Order.h"

int main(){
    try {
        Order order1 = {
            1001,
            Side::BUY,
            10500,
            200,
            1
        };

        std::cout << "INITIAL ORDER\n";
        order1.display();

        std::cout << "\nExecuting 80 shares...\n";

        order1.fill(80);

        std::cout << "\nUPDATED ORDER\n";
        order1.display();


    }

    catch (const std::exception& e) {

        std::cerr << "Error: " << e.what() << '\n';
    }

    return 0;

}





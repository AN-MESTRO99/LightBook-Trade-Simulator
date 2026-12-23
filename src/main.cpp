#include <iostream>
#include "../include/Order.h"

int main(){
     try {
        Order order1 = {
            1002,
            Side::SELL,
            10625,
            150,
            128
        };

        std::cout << "INITIAL ORDER\n";
        order1.display();

        std::cout << "\nExecuting shares...\n";

        order1.fill(200);

        std::cout << "\nUPDATED ORDER\n";
        order1.display();


    }

    catch (const std::exception& e) {

        std::cerr << "Error: " << e.what() << '\n';
    } 


    return 0;

}





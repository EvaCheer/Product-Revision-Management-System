#include <iostream>
#include "./Product.h"
#include "./ProductManager.h"
#include "./ConsoleMenu.h"

int main()
{
    // Product laptop("Laptop");
    // Product mouse("Mouse");
    // int idLaptop = laptop.getId();

    // mouse.addDependency(idLaptop);
    // std::cout << "Id of mouse: " << mouse.getId() << std::endl;
    // std::cout << "Dependencies of mouse: ";
    // mouse.printDependencies();
    // std::cout << std::endl;

    // ProductManager pm;
    // pm.createProduct("Laptop");
    // pm.createProduct("Mouse");
    // pm.printProducts();

    ConsoleMenu menu;
    menu.start();
    
    return 0;
}
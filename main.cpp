#include <iostream>
#include "./Product.h"

int main()
{
    Product laptop("Laptop");
    Product mouse("Mouse");
    int idLaptop = laptop.getId();

    mouse.addDependency(idLaptop);
    std::cout << "Id of mouse: " << mouse.getId() << std::endl;
    std::cout << "Dependencies of mouse: ";
    mouse.printDependencies();
    std::cout << std::endl;
    return 0;
}
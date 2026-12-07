#include "ProductManager.h"

void ProductManager::addProduct(const Product &pr)
{
    products.push_back(pr);
}

ProductManager::ProductManager() : products() {}

// Product class has a copy constructor and a vector can be copied
// but can se just copy a whole vector of Product
ProductManager::ProductManager(const std::vector<Product> &products) : products(products) {}

ProductManager &ProductManager::operator=(const ProductManager &other)
{
    this->products = other.products;
    return *this;
}
ProductManager::ProductManager(const ProductManager &other) : products(other.products) {}

void ProductManager::createProduct(const std::string &name)
{
    addProduct(Product(name));
}

const Product *ProductManager::getProductById(int id)
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
            return &products[i];
    }
    // what should we return if there is no match? throw an error?
    return nullptr;
}

const std::vector<Product> ProductManager::getProductsByStatus(const Status &status)
{
    std::vector<Product> result;
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getStatus() == status)
            result.push_back(products[i]);
    }
    return {};
}

const std::vector<int> ProductManager::getDependents(Product &p)
{
    std::vector<int> result;
    int targetId = p.getId();
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].hasDependency(targetId))
        {
            result.push_back(products[i].getId());
        }
    }
    return result;
}

void ProductManager::printProducts() const
{
    for (size_t i = 0; i < products.size(); i++)
    {
        std::cout << "Name: " << products[i].getName() << std::endl;
        std::cout << "Id: " << products[i].getId() << std::endl;
        std::cout << "Dependencies: ";
        products[i].printDependencies();
        std::cout << "Status: ";
        products[i].printStatus();
        std::cout << std::endl;
        std::cout << "Revision: " << products[i].getRevision() << std::endl;
        std::cout << std::endl;
    }
}
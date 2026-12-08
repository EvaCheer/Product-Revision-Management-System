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

const Product *ProductManager::getProductById(int id) const
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
            return &products[i];
    }
    // what should we return if there is no match? throw an error?
    return nullptr;
}

const std::vector<Product> ProductManager::getProductsByStatus(const Status &status) const
{
    std::vector<Product> result;
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getStatus() == status)
            result.push_back(products[i]);
    }
    return result;
}

const std::vector<int> ProductManager::getDependents(int targetId) const
{
    std::vector<int> result;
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

void ProductManager::updateRevision(int id, const std::string &newRevision)
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
        {
            if (!products[i].isModifiable())
            {
                std::cout << "Can't update revision to a released product." << std::endl;
                return;
            }
            products[i].setRevision(newRevision);
            return;
        }
    }
}

void ProductManager::changeStatus(int id, const Status &newStatus)
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
        {
            products[i].setStatus(newStatus);
            return;
        }
    }
}

bool ProductManager::isInProducts(int id) const
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if(products[i].getId() == id) return true;
    }
    return false;
}

void ProductManager::addDependancy(int productId, int dependancyId)
{
    // both ids must exist!
    if (!isInProducts(productId) || !isInProducts(dependancyId)) {
        std::cout<<"Id not found.\n";
        return;
    }

    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == productId)
        {
            products[i].addDependency(dependancyId);
            return;
        }
    }
}
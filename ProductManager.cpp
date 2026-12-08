#include "ProductManager.h"

void ProductManager::addProduct(const Product &pr)
{
    products.push_back(pr);
}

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
    return nullptr;
}

std::vector<Product> ProductManager::getProductsByStatus(const Status &status) const
{
    std::vector<Product> result;
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getStatus() == status)
            result.push_back(products[i]);
    }
    return result;
}

std::vector<int> ProductManager::getDependents(int targetId) const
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

bool ProductManager::updateRevision(int id, const std::string &newRevision)
{
    if (newRevision.empty())
        return false;
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
        {
            if (!products[i].isModifiable())
            {
                std::cout << "Can't update revision to a released product." << std::endl;
                return false;
            }
            products[i].setRevision(newRevision);
            return true;
        }
    }
    return false;
}

bool ProductManager::changeStatus(int id, const Status &newStatus)
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
        {
            products[i].setStatus(newStatus);
            return true;
        }
    }
    return false;
}

bool ProductManager::isInProducts(int id) const
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == id)
            return true;
    }
    return false;
}

bool ProductManager::addDependency(int productId, int dependencyId)
{
    // both ids must exist!
    if (!isInProducts(productId) || !isInProducts(dependencyId))
    {
        std::cout << "Id not found.\n";
        return false;
    }

    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].getId() == productId)
        {
            if (!products[i].isModifiable())
            {
                std::cout << "Can't add dependency to a released product." << std::endl;
                return false;
            }
            return products[i].addDependency(dependencyId);
        }
    }
    return false;
}
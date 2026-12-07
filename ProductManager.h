#pragma once
#include "./Product.h"

class ProductManager
{
    std::vector<Product> products;

    void addProduct(const Product &pr);

public:
    ProductManager();
    ProductManager(const std::vector<Product> &products);

    ProductManager &operator=(const ProductManager &other);
    ProductManager(const ProductManager &other);

    void createProduct(const std::string &name);

    const Product* getProductById(int id);
    const std::vector<Product> getProductsByStatus(const Status &status);
    const std::vector<int> getDependents(Product &p);

    void printProducts() const;
};
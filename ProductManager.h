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

    const Product* getProductById(int id) const;
    const std::vector<Product> getProductsByStatus(const Status &status) const;
    const std::vector<int> getDependents(int targetId) const;

    void printProducts() const;
    void updateRevision(int id, const std::string& newRevision);
    void changeStatus(int id, const Status& newStatus);
    void addDependancy(int productId, int dependancyId);
    bool isInProducts(int id) const;
};
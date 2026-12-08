#pragma once
#include "./Product.h"

class ProductManager
{
    std::vector<Product> products;

    void addProduct(const Product &pr);

public:
    ProductManager() = default;

    ProductManager &operator=(const ProductManager &) = default;
    ProductManager(const ProductManager &) = default;
    ProductManager &operator=(ProductManager &&) noexcept = default;
    ProductManager(ProductManager &&) noexcept = default;
    ~ProductManager() = default;

    void createProduct(const std::string &name);

    const Product *getProductById(int id) const;
    std::vector<Product> getProductsByStatus(const Status &status) const;
    std::vector<int> getDependents(int targetId) const;

    void printProducts() const;
    bool updateRevision(int id, const std::string &newRevision);
    bool changeStatus(int id, const Status &newStatus);
    bool addDependency(int productId, int dependancyId);
    bool isInProducts(int id) const;
};
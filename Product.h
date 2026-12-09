#pragma once
#include <iostream>
#include <string>
#include <vector>

enum class Status
{
    DRAFT,
    RELEASED,
    OBSOLETE
};

class Product
{
    int id;
    std::string name;
    std::string revision; // A, B, C etc.
    std::vector<int> dependencies;
    Status status;

    static int lastId;

    int generateId();

public:
    Product(std::string name);

    Product(const Product &) = default;
    Product &operator=(const Product &) = default;
    Product(Product &&) noexcept = default;
    Product &operator=(Product &&) noexcept = default;
    ~Product() = default;

    int getId() const;
    const std::string &getName() const;
    const std::string &getRevision() const;
    const std::vector<int> &getDependencies() const;
    Status getStatus() const;

    void setRevision(const std::string &revision);
    bool addDependency(int id);
    void setStatus(const Status st);

    bool hasDependency(int id) const;
    bool hasDependency(const Product &p) const;
    bool isModifiable() const;

    void printDependencies() const;
    void printStatus() const;
    void print() const;
};
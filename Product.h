#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <set>

enum class Status
{
    DRAFT,
    RELEASED,
    OBSOLETE
};

class Product{
    int id; 
    std::string name;
    std::string revision; //A, B, C etc.
    std::vector<int> dependencies;
    Status status;

    //static std::set<int> ids;
    static int lastId;

    int generateId();
    
public:
    Product(std::string name);
    Product(const Product& other);

    Product& operator=(const Product& p);

    int getId() const;
    std::string getRevision() const;
    std::string getName() const;
    std::vector<int> getDependencies() const;
    Status getStatus() const;

    void setRevision(const std::string& revision);
    void setDependencies(const std::vector<int>& dependencies);
    void setStatus(const Status st);

    void addDependency(int id);
    void printDependencies() const;
    void printStatus() const;
    bool hasDependency(int id) const;
    bool hasDependency(const Product& p) const;
    bool isModifiable() const;

};
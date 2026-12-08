#include "Product.h"

// int id;
// std::string name;
// std::string revision;
// std::vector<int> dependencies;
// status state

int Product::lastId = 0;

bool isInVector(const std::vector<int> &v, int n)
{
    for (size_t i = 0; i < v.size(); i++)
    {
        if (v[i] == n)
            return true;
    }
    return false;
}

Product::Product(std::string name) : name(name), id(generateId()),
                                     revision("A"), status(Status::DRAFT), dependencies() {};
Product::Product(const Product &other) : name(other.name), id(other.id),
                                         revision(other.revision), dependencies(other.dependencies),
                                         status(other.status) {};

Product &Product::operator=(const Product &p)
{
    // we keep the value of this->id
    this->name = p.name;
    this->revision = p.revision;
    this->dependencies = p.dependencies;
    this->status = p.status;

    return *this;
}

int Product::getId() const
{
    return id;
}
std::string Product::getRevision() const
{
    return revision;
}
std::string Product::getName() const
{
    return name;
}
std::vector<int> Product::getDependencies() const
{
    return dependencies;
}

Status Product::getStatus() const
{
    return this->status;
}
void Product::setStatus(const Status st)
{
    this->status = st;
}

void Product::setRevision(const std::string &revision)
{
    this->revision = revision;
}
void Product::setDependencies(const std::vector<int> &dependencies)
{
    this->dependencies = dependencies;
}

int Product::generateId()
{
    // increment counter, return the value
    return ++lastId;
}

void Product::addDependency(int id)
{
    // can't have its' own id or duplicates
    if (id == this->id || isInVector(dependencies, id))
        return;
    dependencies.push_back(id);
}

void Product::printDependencies() const
{
    for (size_t i = 0; i < dependencies.size(); i++)
    {
        std::cout << dependencies[i] << " ";
    }
    std::cout << std::endl;
}

void Product::printStatus() const
{
    switch (status)
    {
    case Status::DRAFT:
        std::cout << "Draft";
        break;
    case Status::RELEASED:
        std::cout << "Released";
        break;
    case Status::OBSOLETE:
        std::cout << "Obsolete";
        break;
    default:
        std::cout << "Unknown";
    }
}

bool Product::hasDependency(int id) const
{
    for (size_t i = 0; i < dependencies.size(); i++)
    {
        if (dependencies[i] == id)
            return true;
    }
    return false;
}

bool Product::hasDependency(const Product &p) const
{
    for (size_t i = 0; i < dependencies.size(); i++)
    {
        if (dependencies[i] == p.getId())
            return true;
    }
    return false;
}

bool Product::isModifiable() const {
    return getStatus() != Status::RELEASED;
}
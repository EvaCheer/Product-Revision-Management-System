#include "Product.h"

int Product::lastId = 0;

static bool isInVector(const std::vector<int> &v, int n)
{
    for (size_t i = 0; i < v.size(); i++)
    {
        if (v[i] == n)
            return true;
    }
    return false;
}

Product::Product(std::string name) : id(generateId()), name(name),
                                     revision("A"), dependencies(), status(Status::DRAFT) {}

int Product::getId() const
{
    return id;
}
const std::string &Product::getRevision() const
{
    return revision;
}
const std::string &Product::getName() const
{
    return name;
}
const std::vector<int> &Product::getDependencies() const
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

int Product::generateId()
{
    return ++lastId;
}

bool Product::addDependency(int id)
{
    // can't have its' own id or duplicates
    if (id == this->id || isInVector(dependencies, id))
        return false;
    dependencies.push_back(id);
    return true;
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
    return hasDependency(p.id);
}

bool Product::isModifiable() const
{
    return getStatus() != Status::RELEASED;
}

void Product::print() const {

        std::cout << "Name: " << getName() << std::endl;
        std::cout << "Id: " << getId() << std::endl;
        std::cout << "Dependencies: ";
        printDependencies();
        std::cout << "Status: ";
        printStatus();
        std::cout << std::endl;
        std::cout << "Revision: " << getRevision() << std::endl;
        std::cout << std::endl;
}
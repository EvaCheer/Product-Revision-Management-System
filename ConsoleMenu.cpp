#include "./ConsoleMenu.h"

void ConsoleMenu::printMenu() const
{
    std::cout << "\n=== Product Manager ===\n"
              << "1.Create product.\n"
              << "2.List all products.\n"
              << "3.Update revision\n"
              << "4.Change status.\n"
              << "5.Add dependency.\n"
              << "6. Show dependents of a product\n"
              << "7. List products by status\n"
              << "0. Exit\n";
}

void ConsoleMenu::handleCreateProduct()
{
    std::string name = readLine("Name of product: ");
    if (name.empty())
    {
        std::cout << "Name can't be empty.\n";
        return;
    }
    pm.createProduct(name);
    std::cout << "Product created!\n";
}

void ConsoleMenu::handleListAll() const
{
    pm.printProducts();
}

void ConsoleMenu::handleUpdateRevision()
{
    int id = getInput("Choose id: ");
    std::string newRevision = readLine("Update revision to: ");
    if (newRevision.empty())
    {
        std::cout << "Revision can't be empty\n";
        return;
    }
    if (pm.updateRevision(id, newRevision))
        std::cout << "Revision updated.\n";
    else
        std::cout << "Could not update revision.\n";
}

void ConsoleMenu::handleChangeStatus()
{ // DRAFT, RELEASED, OBSOLETE
    int id = getInput("Choose id: ");
    // if the status of the product with this id is RELEASED, show only "Change to obsolete. y/n"
    // else show 1.Released 2.Obsolete
    if (pm.getProductById(id)->getStatus() == Status::RELEASED)
    {
        std::string ans = readLine("Change to obsolete. y/n\n");
        if (ans != "y" || ans != "n")
        {
            std::cout << "Input: " << ans;
            std::cout << "Incorrect input.\n";
        }
        else if (ans == "y")
        {
            pm.changeStatus(id, Status::OBSOLETE);
            std::cout << "Status changed to obsolete.\n";
        }
        return;
    }
    if (pm.getProductById(id)->getStatus() == Status::DRAFT)
    {
        std::cout << "Change status to: \n"
                  << "1. Released;\n"
                  << "2. Obsolete.\n";
        int choice = getInput("");
        if (choice != 1 && choice != 2)
        {
            std::cout << "Incorrect input.\n";
        }
        else if (choice == 1)
        {
            pm.changeStatus(id, Status::RELEASED);
            std::cout << "Status changed to released.\n";
        }
        else if (choice == 2)
        {
            pm.changeStatus(id, Status::OBSOLETE);
            std::cout << "Status changed to obsolete.\n";
        }
        return;
    }
    std::cout << "Can't change status to an obsolete product.\n";
}
void ConsoleMenu::handleAddDependency()
{
    int id = getInput("Choose id: ");
    int dep = getInput("New dependency: ");

    if (pm.addDependency(id, dep))
    {
        std::cout << "Dependency added." << std::endl;
    }
}
void ConsoleMenu::handleShowDependents() const
{
    int id = getInput("Choose id: ");
    std::vector<int> dep = pm.getDependents(id);

    for (size_t i = 0; i < dep.size(); i++)
    {
        std::cout << dep[i] << " ";
    }
    std::cout << std::endl;
}
void ConsoleMenu::handleListByStatus() const
{
    int choice = getInput("1.Draft\n2.Released\n3.Obsolete");
    std::vector<Product> res;
    switch(choice) {
        case 1:
            res = pm.getProductsByStatus(Status::DRAFT);
        break;
        case 2:
            res = pm.getProductsByStatus(Status::RELEASED);
        break;
        case 3:
            res = pm.getProductsByStatus(Status::OBSOLETE);
        break;
        default:
            std::cout<<"Incorrect input."<<std::endl;
            return;
    }
    for(size_t i =0; i< res.size(); i++) {
        res[i].print();
    }
    std::cout<<std::endl;
}

std::string ConsoleMenu::readLine(const std::string &prompt)
{
    std::cout << prompt << std::endl;

    std::string line;
    std::getline(std::cin, line);
    return line;
}

int ConsoleMenu::getInput(const std::string &prompt) const
{
    int choice;
    while (true)
    {
        std::cout << prompt << std::endl;
        if (std::cin >> choice)
        {

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        if (std::cin.eof())
            return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please, enter a number.\n";
    }
}

void ConsoleMenu::start()
{
    int choice;
    do
    {
        printMenu();
        choice = getInput("Your choice: ");

        switch (choice)
        {
        case 1:
            handleCreateProduct();
            break;
        case 2:
            handleListAll();
            break;
        case 3:
            handleUpdateRevision();
            break;
        case 4:
            handleChangeStatus();
            break;
        case 5:
            handleAddDependency();
            break;
        case 6:
            handleShowDependents();
            break;
        case 7:
            handleListByStatus();
            break;
        case 0:
            std::cout << "Bye!\n";
            break;
        }
    } while (choice != 0);
}
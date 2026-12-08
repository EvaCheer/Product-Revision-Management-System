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

void ConsoleMenu::handleListAll() const {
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

void ConsoleMenu::handleChangeStatus() {}
void ConsoleMenu::handleAddDependency() {}
void ConsoleMenu::handleShowDependents() const
{
}
void ConsoleMenu::handleListByStatus() const {}

std::string ConsoleMenu::readLine(const std::string &prompt)
{
    std::cout << prompt << std::endl;

    std::string line;
    std::getline(std::cin, line);
    return line;
}

int ConsoleMenu::getInput(const std::string &prompt) const
{
    std::cout << prompt << std::endl;
    int choice;
    std::cin >> choice;

    return choice;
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
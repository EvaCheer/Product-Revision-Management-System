#pragma once
#include "./ProductManager.h"

//  << "1.Create product.\n"
//               << "2.List all products.\n"
//               << "3.Update revision\n"
//               << "4.Change status.\n"
//               << "5.Add dependancy.\n"
//               << "6. Show dependents of a product\n"
//               << "7. List products by status\n"

class ConsoleMenu{
    ProductManager pm;


    void printMenu() const;
    int getInput(const std::string &prompt) const;
    std::string readLine(const std::string& prompt);

    void handleCreateProduct();
    void handleListAll() const;
    void handleUpdateRevision();
    void handleChangeStatus();
    void handleAddDependency();
    void handleShowDependents() const;
    void handleListByStatus() const;


public:
    void start();
};
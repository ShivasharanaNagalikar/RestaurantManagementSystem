#pragma once

#include <vector>
#include <memory>

#include "Menu.h"
#include "OrderManager.h"
#include "Restaurant.h"

class ConsoleUI
{
private:
    Menu& menu;
    OrderManager& orderManager;
    const std::vector<std::unique_ptr<Restaurant>>& restaurants;

    void displayMainMenu() const;
    void displayRestaurants() const;
    void displayMenu() const;
    void createOrder();
    void displayOrders() const;

public:
    ConsoleUI(
        Menu& menu,
        OrderManager& orderManager,
        const std::vector<std::unique_ptr<Restaurant>>& restaurants);

    void run();
};
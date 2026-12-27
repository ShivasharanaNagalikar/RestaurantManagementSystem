#include "ConsoleUI.h"
#include <iostream>

ConsoleUI::ConsoleUI(
    Menu& menu,
    OrderManager& orderManager,
    const std::vector<std::unique_ptr<Restaurant>>& restaurants)
    : menu(menu),
    orderManager(orderManager),
    restaurants(restaurants)
{
}

void ConsoleUI::displayMainMenu() const
{
    std::cout << "\n========== RESTAURANT MANAGEMENT ==========\n";
    std::cout << "1. View Restaurants\n";
    std::cout << "2. View Menu\n";
    std::cout << "3. Create Order\n";
    std::cout << "4. View Orders\n";
    std::cout << "5. Exit\n";
    std::cout << "Enter your choice: ";
}

void ConsoleUI::run()
{
    int choice = 0;

    do
    {
        displayMainMenu();
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            displayRestaurants();
            break;

        case 2:
            displayMenu();
            break;

        case 3:
            createOrder();
            break;

        case 4:
            displayOrders();
            break;

        case 5:
            std::cout << "\nThank you for visiting!\n";
            break;

        default:
            std::cout << "\nInvalid choice. Please try again.\n";
            break;
        }

    } while (choice != 5);
}

void ConsoleUI::displayRestaurants() const
{
    std::cout << "\n========== RESTAURANTS ==========\n";

    for (const auto& restaurant : restaurants)
    {
        restaurant->displayHotelDetails();
        std::cout << "-------------------\n";
    }
}

void ConsoleUI::displayMenu() const
{
    std::cout << "\n========== MENU ==========\n";
    menu.displayMenu();
}

void ConsoleUI::createOrder()
{
    int orderID = orderManager.createOrder();

    std::cout << "\nOrder created successfully. Order ID: "
        << orderID << '\n';

    int itemID;
    int quantity;

    while (true)
    {
        std::cout << "\nEnter Menu Item ID (0 to finish): ";
        std::cin >> itemID;

        if (itemID == 0)
            break;

        std::cout << "Enter Quantity: ";
        std::cin >> quantity;

        try
        {
            if (orderManager.addItemToOrder(orderID, itemID, quantity))
                std::cout << "Item added successfully.\n";
            else
                std::cout << "Invalid Order ID or Menu Item ID.\n";
        }
        catch (const std::invalid_argument& ex)
        {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }

    const Order* order = orderManager.getOrder(orderID);

    if (order != nullptr)
        order->displayOrder();
}

void ConsoleUI::displayOrders() const
{
    std::cout << "\n========== EXISTING ORDERS ==========\n";

    const auto& orders = orderManager.getOrders();

    if (orders.empty())
    {
        std::cout << "No orders available.\n";
        return;
    }

    for (const auto& order : orders)
    {
        order->displayOrder();
        std::cout << "==============================\n";
    }
}
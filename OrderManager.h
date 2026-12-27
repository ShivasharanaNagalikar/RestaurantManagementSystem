#pragma once

#include <vector>
#include <memory>
#include "Menu.h"
#include "Order.h"

class OrderManager
{
private:
    Menu& menu;
    std::vector<std::unique_ptr<Order>> orders;
    int nextOrderID;

public:
    explicit OrderManager(Menu& menu);

    int createOrder();

    bool addItemToOrder(int orderID, int itemID, int quantity);

    Order* getOrder(int orderID);
    const Order* getOrder(int orderID) const;

    const std::vector<std::unique_ptr<Order>>& getOrders() const;
};
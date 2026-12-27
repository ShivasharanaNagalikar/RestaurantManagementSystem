#include "OrderManager.h"
#include <utility>

OrderManager::OrderManager(Menu& menu)
    : menu(menu), nextOrderID(1001)
{
}


int OrderManager::createOrder()
{
    int orderID = nextOrderID++;

    orders.push_back(std::make_unique<Order>(orderID));

    return orderID;
}

Order* OrderManager::getOrder(int orderID)
{
    for (const auto& order : orders)
    {
        if (order->getOrderID() == orderID)
            return order.get();
    }

    return nullptr;
}

const Order* OrderManager::getOrder(int orderID) const
{
    for (const auto& order : orders)
    {
        if (order->getOrderID() == orderID)
            return order.get();
    }

    return nullptr;
}

bool OrderManager::addItemToOrder(int orderID, int itemID, int quantity)
{
    Order* order = getOrder(orderID);

    if (order == nullptr)
        return false;

    const MenuItem* item = menu.getItemById(itemID);

    if (item == nullptr)
        return false;

    order->addOrderItem(*item, quantity);

    return true;
}

const std::vector<std::unique_ptr<Order>>& OrderManager::getOrders() const
{
    return orders;
}
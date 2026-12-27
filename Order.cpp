#include "Order.h"
#include <vector>
#include <memory>
#include <iostream>

Order::Order(int id) : orderID(id) {}

void Order::addOrderItem(const MenuItem& item, int quantity)
{
    

    for (auto& orderItem : orderItems)
    {
        if (orderItem->getItemID() == item.getItemID())
        {
            orderItem->increaseQuantity(quantity);
            return;
        }   
    }
    orderItems.push_back(
        std::make_unique<OrderItem>(item, quantity)
    );
}

void Order::displayOrder() const
{
    std::cout << "\nOrder ID: " << orderID << "\n";
    std::cout << "--------------------------------\n";

    for (const auto& item : orderItems)
    {
        std::cout << "Item ID: " << item->getItemID() << "\n";
        std::cout << "Item Name: " << item->getItemName() << "\n";
        std::cout << "Unit Price: " << item->getUnitPrice() << "\n";
        std::cout << "Quantity: " << item->getQuantity() << "\n";
        std::cout << "Line Total: " << item->getLineTotal() << "\n";
        std::cout << "--------------------------------\n";
    }

    std::cout << "Order Total: " << getTotalAmount() << "\n";
}

double Order::getTotalAmount() const
{
    double total = 0.0;

    for (const auto& item : orderItems)
    {
        total += item->getLineTotal();
    }
    return total;
}

int Order::getOrderID() const
{
    return orderID;
}
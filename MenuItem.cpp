#include "MenuItem.h"

MenuItem::MenuItem(int id, std::string name, double price)
    : itemID(id), itemName(name), itemPrice(price)
{
}

int MenuItem::getItemID() const
{
    return itemID;
}

double MenuItem::getItemPrice() const
{
    return itemPrice;
}

const std::string& MenuItem::getItemName() const
{
    return itemName;
}
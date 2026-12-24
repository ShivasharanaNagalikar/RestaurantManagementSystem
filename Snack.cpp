#include <iostream>
#include "MenuItem.h"
#include "Snack.h"

Snack::Snack(int id, std::string name, double price) : MenuItem(id, name, price) {}

void Snack::displayItem() const
{
	std::cout << "Snack Item: " << std::endl;
	std::cout << "ID: " << getItemID() << std::endl;
	std::cout << "Name: " << getItemName() << std::endl;
	std::cout << "Price: INR:" << getItemPrice() << std::endl;
}
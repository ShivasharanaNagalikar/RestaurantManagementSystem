#include "MenuItem.h"
#include "Beverage.h"
#include <iostream>


Beverage::Beverage(int id, std::string name, double price) : MenuItem(id, name, price) {}

void Beverage::displayItem() const 
{
	std::cout << "Beverage Item: " << std::endl;
	std::cout << "ID: " << getItemID() << std::endl;
	std::cout << "Name: " << getItemName() << std::endl;
	std::cout << "Price: INR:" << getItemPrice() << std::endl;
}
#include "MenuItem.h"
#include <iostream>
#include "MainCourse.h"

MainCourse::MainCourse(int id, std::string name, double price) : MenuItem(id, name, price) {}

void MainCourse::displayItem() const 
{
	std::cout << "Main Course Item: " << std::endl;
	std::cout << "ID: " << getItemID() << std::endl;
	std::cout << "Name: " << getItemName() << std::endl;
	std::cout << "Price: INR:" << getItemPrice() << std::endl;
}

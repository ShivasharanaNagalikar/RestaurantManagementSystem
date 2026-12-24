#include <iostream>
#include <vector>
#include <memory>
#include "Menu.h"
#include "MainCourse.h"
#include "Snack.h"
#include "Beverage.h"

int main()
{

	Menu m;
	auto mainCourse = std::make_unique<MainCourse>(1, "Veg Biriyani", 250.0);
	m.addItem(std::move(mainCourse));

	auto snack = std::make_unique<Snack>(2, "French Fries", 150.0);
	m.addItem(std::move(snack));
	
	auto beverage = std::make_unique<Beverage>(3, "Coca Cola", 100.0);
	m.addItem(std::move(beverage));

	m.displayMenu();

	if (m.containsItem(4))
		std::cout << "Item Found" << std::endl;
	else
		std::cout << "Item Not Found" << std::endl;
	
	return 0;

}


#include <iostream>
#include <vector>
#include <memory>
#include "Menu.h"
#include "MainCourse.h"
#include "Snack.h"
#include "Beverage.h"
#include "FusionRestaurant.h"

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

	FusionRestaurant fusion(
		101,
		"Global Flavours",
		"Bengaluru",
		"Tacos",
		"Biryani"
	);

	fusion.displayHotelDetails();
	
	Restaurant* restaurant = new FusionRestaurant(
		101, "Global Flavours", "Bengaluru", "Tacos", "PannerManchurain"
	);

	restaurant->displayHotelDetails();

	delete restaurant;


	/*---------------------------------------------------*/
	std::cout << "||-----------------------------------------------||" << std::endl;
	std::vector<std::unique_ptr<Restaurant>> restaurants;

	restaurants.push_back(
		std::make_unique<MexicanRestaurant>(
			101, "Taco House", "Bengaluru", "Tacos"));

	restaurants.push_back(
		std::make_unique<IndianRestaurant>(
			102, "Spice Garden", "Mysuru", "Biryani"));

	restaurants.push_back(
		std::make_unique<FusionRestaurant>(
			103, "Global Flavours", "Bengaluru", "Tacos", "Biryani"));

	for (const auto& restaurant : restaurants)
	{
		restaurant->displayHotelDetails();
		std::cout << "-------------------\n";
	}

	return 0;

}


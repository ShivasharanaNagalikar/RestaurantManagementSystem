#include <iostream>
#include <vector>
#include <memory>

#include "Menu.h"
#include "MainCourse.h"
#include "Snack.h"
#include "Beverage.h"

#include "Restaurant.h"
#include "MexicanRestaurant.h"
#include "IndianRestaurant.h"
#include "FusionRestaurant.h"

#include "OrderManager.h"
#include "ConsoleUI.h"

int main()
{
    // 1. Initialize Menu
    Menu menu;

    menu.addItem(std::make_unique<MainCourse>(1, "Veg Biriyani", 250.0));
    menu.addItem(std::make_unique<Snack>(2, "French Fries", 150.0));
    menu.addItem(std::make_unique<Beverage>(3, "Coca Cola", 100.0));

    // 2. Initialize Restaurants
    std::vector<std::unique_ptr<Restaurant>> restaurants;

    restaurants.push_back(std::make_unique<MexicanRestaurant>(
        101, "Taco House", "Bengaluru", "Tacos"));

    restaurants.push_back(std::make_unique<IndianRestaurant>(
        102, "Spice Garden", "Mysuru", "Biryani"));

    restaurants.push_back(std::make_unique<FusionRestaurant>(
        103, "Global Flavours", "Bengaluru", "Tacos", "Biryani"));

    // 3. Initialize OrderManager
    OrderManager orderManager(menu);

    // 4. Initialize ConsoleUI
    ConsoleUI consoleUI(menu, orderManager, restaurants);

    // 5. Start application
    consoleUI.run();

    return 0;
}
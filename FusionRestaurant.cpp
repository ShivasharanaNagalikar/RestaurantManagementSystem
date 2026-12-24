#include "FusionRestaurant.h"
#include<string>
#include<iostream>

FusionRestaurant::FusionRestaurant(int id,
	const std::string& name, 
	const std::string& address,
	const std::string& mspec,
	const std::string& ispec) : Restaurant(id, name, address),
	MexicanRestaurant(id,name,address,mspec), IndianRestaurant(id,name,address,ispec) {
}

void FusionRestaurant::displayHotelDetails() const
{
	std::cout << "Restaurant ID: " << getRestaurantID() << std::endl;
	std::cout << "Restaurant Name: " << getRestaurantName() << std::endl;
	std::cout << "Restaurant Address: " << getAddress() << std::endl;
	std::cout << "Mexican Speciality: " << MexicanRestaurant::getSpeciality() << std::endl;
	std::cout << "Indian Speciality: " << IndianRestaurant::getSpeciality() << std::endl;
	
}

FusionRestaurant:: ~FusionRestaurant(){}
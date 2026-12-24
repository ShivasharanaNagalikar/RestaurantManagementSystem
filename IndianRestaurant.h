#pragma once
#include "Restaurant.h"
#include<string>

class IndianRestaurant : virtual public Restaurant
{
private:
	std::string speciality;

public:
	IndianRestaurant(int id,
		const std::string& name,
		const std::string& address,
		const std::string& spec);

	void displayHotelDetails() const override ;
	const std::string& getSpeciality() const;

};


#pragma once
#include<string>
class Restaurant
{
	int restaurantID;
	std::string restaurantName;
	std::string address;

public:
	Restaurant(int id, std::string name, std::string add) : restaurantID(id), restaurantName(name), address(add)
	{

	}

	virtual void displayHotelDetails() const = 0;
	virtual ~Restaurant() = default; 
};


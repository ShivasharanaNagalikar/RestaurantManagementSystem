#pragma once
#include<string>
class Restaurant
{
	int restaurantID;
	std::string restaurantName;
	std::string address;

public:
	Restaurant(int id, const std::string& name, const std::string& add); 

	virtual void displayHotelDetails() const = 0;
	virtual ~Restaurant() = default; 

	int getRestaurantID() const;

	const std::string& getRestaurantName() const;

	const std::string& getAddress() const;
		
};


/*
 why two const at line 17 
First: the returned string cannot be modified through the returned reference.

Second:This means the member function promises not to modify the object's member variables.
*/
#pragma once
#include <string>

class MenuItem
{ 
	int itemID;
	std::string itemName;
	double itemPrice;

public:

	MenuItem(int id,std::string name, double price);

	virtual void displayItem() const = 0;

	int getItemID() const;

	const std::string& getItemName() const;

	double getItemPrice() const;

	virtual ~MenuItem() = default;
};
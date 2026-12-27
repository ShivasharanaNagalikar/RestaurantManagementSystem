#pragma once

#include <string>
#include "MenuItem.h"

class OrderItem
{
private:
	int itemID;
	std::string itemName;
	double unitPrice;
	int quantity;

	

public:
	OrderItem(const MenuItem& item, int q);

	int getItemID() const;
	const std::string& getItemName() const;
	double getUnitPrice() const;
	int getQuantity() const;
	
	double getLineTotal() const;

	void increaseQuantity(int additonalQuantity) ;
	//void addOrderItem(const MenuItem& item, int quantity);
};


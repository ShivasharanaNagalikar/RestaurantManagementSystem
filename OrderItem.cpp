#include "OrderItem.h"
#include <stdexcept>

OrderItem :: OrderItem(const MenuItem& item, int q):
itemID(item.getItemID()),unitPrice(item.getItemPrice()), itemName(item.getItemName()),quantity(q)
{
	if (quantity <= 0)
	{
		throw std::invalid_argument("Quantity must be greater than zero");
	}
}


double OrderItem::getUnitPrice() const
{
	return unitPrice;
}

int OrderItem::getItemID() const
{
	return itemID;
}

const std::string& OrderItem::getItemName() const
{
	return itemName;
}

int OrderItem::getQuantity() const
{
	return quantity;
}
double OrderItem::getLineTotal() const
{
	
	return unitPrice * quantity;
}

void OrderItem::increaseQuantity(int additionalQuantity) 
{
	if (quantity <= 0)
	{
		throw std::invalid_argument("Quantity must be greater than zero");
	}
	quantity += additionalQuantity;

}
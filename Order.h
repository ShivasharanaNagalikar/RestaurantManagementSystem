#pragma once
#include <vector>
#include "OrderItem.h"
#include <memory>

class Order
{
private:
	int orderID;
	std::vector<std::unique_ptr<OrderItem>> orderItems;
public:

	Order(int id);

	void addOrderItem(const MenuItem& item, int quantity);

	void displayOrder() const;

	double getTotalAmount() const;

	int getOrderID() const;
};


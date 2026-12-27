#include<iostream>
#include "Menu.h"
#include <utility>

void Menu::addItem(std::unique_ptr<MenuItem> item)
{
	if (!item)
		return;

	auto it = findItem(item->getItemID());

	if (it == items.end())
	{
		items.push_back(std::move(item));
	}
	else
	{
		std::cout << "Duplicate Item" << std::endl;

	}
}

void Menu::displayMenu() const
{
	for (const auto& item : items)
	{
		item->displayItem();
		std::cout << "\n";
	}
}

bool Menu::removeItem(int id)
{
	auto it = findItem(id);

	if (it == items.end())
		return false;

	items.erase(it);
	return true;
}

std::vector<std::unique_ptr<MenuItem>>::iterator Menu::findItem(int itemId)
{
	for (auto it = items.begin(); it != items.end(); ++it)
	{
		if ((*it)->getItemID() == itemId)
			return it;
	}
	return items.end();
}

bool Menu::containsItem(int id) const
{
	for (const auto& item : items)
	{
		if (item->getItemID() == id)
			return true;
	}

	return false;
}

const MenuItem* Menu::getItemById(int itemId) const
{
	for (const auto& item : items)
	{
		if (item->getItemID() == itemId)
			return item.get();
	}

	return nullptr;
}
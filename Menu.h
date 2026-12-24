#pragma once
#include <vector>
#include <memory>
#include "MenuItem.h"
#include <utility>

class Menu
{
private:
    std::vector<std::unique_ptr<MenuItem>> items;

public:
    
    void addItem(std::unique_ptr<MenuItem> item);
    void displayMenu() const;
	bool removeItem(int id);

    bool containsItem(int itemId) const;

    std::vector<std::unique_ptr<MenuItem>>::iterator findItem(int itemId);
	~Menu() = default;
};
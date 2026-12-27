#pragma once

#include <vector>
#include <memory>
#include "MenuItem.h"

class Menu
{
private:
    std::vector<std::unique_ptr<MenuItem>> items;

    std::vector<std::unique_ptr<MenuItem>>::iterator
        findItem(int itemId);

public:
    void addItem(std::unique_ptr<MenuItem> item);

    void displayMenu() const;

    bool removeItem(int id);

    bool containsItem(int itemId) const;

    const MenuItem* getItemById(int itemId) const;

    ~Menu() = default;
};
#pragma once
#include "MenuItem.h"

class Beverage : public MenuItem
{
public:
    Beverage(int id, std::string name, double price);

    void displayItem() const override;
};
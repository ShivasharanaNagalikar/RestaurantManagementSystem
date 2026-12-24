#pragma once
#include "MenuItem.h"

class Snack : public MenuItem
{
public:
    Snack(int id, std::string name, double price);

    void displayItem() const override;
};
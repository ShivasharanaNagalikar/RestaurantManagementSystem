#pragma once
#include "MenuItem.h"

class MainCourse : public MenuItem
{
public:
    MainCourse(int id, std::string name, double price);

    void displayItem() const override;
};
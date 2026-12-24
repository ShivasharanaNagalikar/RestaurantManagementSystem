#include "Restaurant.h"

Restaurant::Restaurant(int id, const std::string& name, const std::string& add) : restaurantID(id), restaurantName(name), address(add)
{

}

int Restaurant::getRestaurantID() const
{
    return restaurantID;
}

const std::string& Restaurant::getRestaurantName() const
{
    return restaurantName;
}

const std::string& Restaurant::getAddress() const
{
    return address;
}

/*
* Why const std::string&?
- const: Prevents callers from modifying the original string through the returned reference.
- &: Avoids copying the string.
- const after the function: Guarantees the getter doesn't modify the object.
*/
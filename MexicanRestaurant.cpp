#include "MexicanRestaurant.h"
#include <iostream>

MexicanRestaurant::MexicanRestaurant(
    int id,
    const std::string& name,
    const std::string& address,
    const std::string& spec)
    : Restaurant(id, name, address),
    speciality(spec)
{
}
void MexicanRestaurant::displayHotelDetails() const
{
    std::cout << "Restaurant ID: " << getRestaurantID() << std::endl;
    std::cout << "Restaurant Name: " << getRestaurantName() << std::endl;
    std::cout << "Restaurant Address: " << getAddress() << std::endl;
    std::cout << "Restaurant Speciality: " << speciality << std::endl;
}

const std::string& MexicanRestaurant::getSpeciality() const
{
    return speciality;
}


#pragma once
#include "Restaurant.h"

class MexicanRestaurant : virtual public Restaurant
{
private:
    std::string speciality;

public:
    MexicanRestaurant(
        int id,
        const std::string& name,
        const std::string& address,
        const std::string& spc);

    void displayHotelDetails() const override;
    const std::string& getSpeciality() const;
};

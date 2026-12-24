#pragma once
#include "MexicanRestaurant.h"
#include "IndianRestaurant.h"


class FusionRestaurant : public MexicanRestaurant, public IndianRestaurant
{

public:
	FusionRestaurant(int id,
		const std::string& name,
		const std::string& address,
		const std::string& mspec,
		const std::string& ispec);

	void displayHotelDetails() const override;
	~FusionRestaurant();
};


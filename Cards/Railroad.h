#pragma once
#include <string>
#include <array>

#include "RentableCard.h"
#include "../Constants.h"

class Player;

class Railroad: public RentableCard {
public:
	Railroad(
		std::string name,
		int price,
		std::array<int, NUM_RAILROADS> rent
	);

	std::array<int, NUM_RAILROADS> rent; // the 4 levels of rent based on number owned
	
	int getRentAmount(Game& game) override;
	void display() override;
	void resolve(Player* player, Game* game) override;
};


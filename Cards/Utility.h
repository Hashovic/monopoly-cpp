#pragma once
#include <string>
#include <array>

#include "RentableCard.h"

#include "../Constants.h"

class Player;

class Utility: public RentableCard {
public:
	Utility(
		std::string name,
		int price,
		std::array<int, NUM_UTIL> multiplier
	);

	std::array<int, NUM_UTIL> multiplier; //the multiplier based on number owned
	
	int getMultiplier(Game& game);

	int getRentAmount(Game& game) override;
	void display() override;
	void resolve(Player* player, Game* game) override;
};


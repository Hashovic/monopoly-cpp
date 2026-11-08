#pragma once
#include <string>
#include <array>

#include "RentableCard.h"

#include "../../Constants.h"

class Player;

class Utility: public RentableCard {
public:
	Utility(
		std::string name,
		int price
	);

	int getMultiplier(Board& board);

	int getRentAmount(Game& game) override;
	std::vector<ActionResult> resolve(Player& player, Game& game) override;

	std::array<int, NUM_UTIL> getRawMultiplier();


private:
	std::array<int, NUM_UTIL> multiplier; //the multiplier based on number owned
};

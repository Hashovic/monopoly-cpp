#pragma once
#include <string>
#include <array>

#include "RentableCard.h"
#include "../../Constants.h"

class Player;

class Railroad: public RentableCard {
public:
	Railroad(std::string name, int price);

	int getRentAmount(Game& game) override;
	std::vector<ActionResult> resolve(Player& player, Game& game) override;

	std::array<int, NUM_RAILROADS> getRawRent();
private:
	std::array<int, NUM_RAILROADS> rent;
};

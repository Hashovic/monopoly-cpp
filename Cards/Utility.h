#pragma once
#include <string>
#include <array>

#include "Card.h"

#define NUM_UTIL 2

class Player;

class Utility: public Card {
public:
	Utility(
		std::string name,
		int price,
		std::array<int, NUM_UTIL> multiplier
	);

	std::string name;
	int price;

	std::array<int, NUM_UTIL> multiplier; //the multiplier based on number owned

	int getMortgageValue();
	int getUnmortgageValue();

	void mortgage();
	void unmortgage();

	void resolve(Player* player, Game* game) override;
private:
	Player *owner = nullptr;
	bool isMortgaged = false;
};


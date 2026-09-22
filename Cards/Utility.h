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
		int boardLocation,
		int price,
		int mortgageValue,
		std::array<int, NUM_UTIL> multiplier
	);

	std::string name;
	int boardLocation;
	int price;
	int mortgageValue;

	std::array<int, NUM_UTIL> multiplier; //the multiplier based on number owned

	void mortgage();
	void unmortgage();

	void resolve(Player *player) override;
private:
	Player *owner = nullptr;
	bool isMortgaged = false;
};


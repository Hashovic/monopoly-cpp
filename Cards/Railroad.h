#pragma once
#include <string>
#include <array>

#include "Card.h"

#define NUM_RAILROADS 4

class Player;

class Railroad: public Card {
public:
	Railroad(
		std::string name,
		int boardLocation,
		int price,
		int mortgageValue,
		std::array<int, NUM_RAILROADS> rent
	);

	std::string name;
	int boardLocation;
	int price;
	int mortgageValue;

	std::array<int, NUM_RAILROADS> rent; // the 4 levels of rent based on number owned

	void mortgage();
	void unmortgage();

	void resolve(Player *player) override;
private:
	Player *owner = nullptr;
	bool isMortgaged = false;
};


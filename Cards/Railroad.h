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
		int price,
		std::array<int, NUM_RAILROADS> rent
	);

	std::string name;
	int price; // can calculate both mortgage and unmortgage values from price when needed

	std::array<int, NUM_RAILROADS> rent; // the 4 levels of rent based on number owned
	
	int getMortgageValue();
	int getUnmortgageValue();

	Player* whoOwnsMe();

	void mortgage();
	void unmortgage();

	void resolve(Player* player, Game* game) override;
private:
	Player *owner = nullptr;
	bool isMortgaged = false;
};


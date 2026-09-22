#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class Property: public Card {
public:
	Property(
		std::string name,
		int colorSetId,
		int price,
		int pricePerHouse,
		std::array<int, MAX_HOUSES> rent
	);

	std::string name;
	int colorSetId;
	int price; // price to purchase
	int pricePerHouse; // sell house value is half pricePerHouse

	std::array<int, MAX_HOUSES> rent; // index 0 = 0 house, 1 = 1 house,...
	
	void addHouse();
	void removeHouse();

	int getMortgageValue();
	int getUnmortgageValue();

	void mortgage();
	void unmortgage();

	Player* whoOwnsMe();
	void changeOwnershipTo(Player *player);

	void resolve(Player *player) override;

private:
	Player *owner = nullptr;
	int numHouses;
	bool isMortgaged = false;
};


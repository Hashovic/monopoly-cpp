#pragma once
#include <string>
#include <array>
#include "../Constants.h"

#include "Card.h"

class RentableCard : public Card {
public:
	RentableCard(std::string name, int price);

	int getPrice();

	Player* whoOwnsMe();
	void changeOwnershipTo(Player *player);

	void mortgage();
	void unmortgage();
	bool getMortgageStatus();

	int getMortgageValue();
	int getUnmortgageValue();

private:
	int price; // price to purchase
	Player* owner = nullptr; // owner pointer
	bool isMortgaged = false; // mortgage status
};


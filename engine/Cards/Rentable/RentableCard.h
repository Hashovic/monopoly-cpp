#pragma once

#include "../Card.h"
#include <string>

class RentableCard: public Card {
public:
	RentableCard(std::string name, int price);

	int getPrice();

	Player* whoOwnsMe();
	void changeOwnershipTo(Player *player);

	// void mortgage();
	// void unmortgage();
	// bool getMortgageStatus();
	//
	// int getMortgageValue();
	// int getUnmortgageValue();
	//
	// virtual int getRentAmount(Game& game) = 0;

private:
	int price; // price to purchase
	Player* owner = nullptr;
	// bool isMortgaged = false;
};

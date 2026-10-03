#pragma once
#include <string>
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

	virtual int getRentAmount() = 0;
	virtual void display() = 0;

private:
	int price; // price to purchase
	Player* owner = nullptr; // owner pointer
	bool isMortgaged = false; // mortgage status
};


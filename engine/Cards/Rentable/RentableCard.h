#pragma once

#include "../Card.h"
#include <string>

class Board;

class RentableCard: public Card {
public:
	RentableCard(std::string name, int price);

	int getPrice();

	Player* whoOwnsMe();
	virtual void changeOwnershipTo(Player *player, Board&);

	void mortgage();
	void unmortgage();
	bool getMortgageStatus();
	
	int getMortgageValue();
	int getUnmortgageValue();
	
	virtual int getRentAmount(Game& game) = 0;
	ActionResult purchase(Player* player, Board& board);
	ActionResult purchase(Player* player, Board& board, int bidAmount);

private:
	int price; // price to purchase
	Player* owner = nullptr;
	bool isMortgaged = false;
};

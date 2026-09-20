#pragma once

#include "Card.h"

class Player;

class Board {
public:
	void addMoney(int amount, Player *player);
	void removeMoney(int amount, Player *player);

	void move(int spaces, Player *player);

	Card cards[36]; // actual cards
};

#pragma once

#include "Card.h"
#include <array>

class Player;

class Board {
public:
	Board();
	void addMoney(int amount, Player *player);
	void removeMoney(int amount, Player *player);

	void move(int spaces, Player *player);

	std::array<Card, 36> cards; // actual cards
};

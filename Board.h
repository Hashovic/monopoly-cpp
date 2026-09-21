#pragma once

#include "Cards/Property.h"
#include <array>

class Player;

class Board {
public:
	Board();
	void addMoney(int amount, Player *player);
	void removeMoney(int amount, Player *player);

	void move(int spaces, Player *player);

	std::array<Property, 36> cards; // actual cards
};

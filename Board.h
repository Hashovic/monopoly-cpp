#pragma once

#include <array>
#include <memory>
#include "Cards/Card.h"

#define NUM_CARDS 40

class Player;

class Board {
public:
	Board();
	void addMoney(int amount, Player *player);
	void removeMoney(int amount, Player *player);

	void setup();

	void move(int spaces, Player *player);

	std::array<std::unique_ptr<Card>, NUM_CARDS> cards; // actual cards
};

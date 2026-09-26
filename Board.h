#pragma once

#include <array>
#include <memory>
#include <string>
#include "Cards/Card.h"
#include "Constants.h"


class Player;

class Board {
public:
	Board();
	void addMoney(int amount, Player *player);
	void removeMoney(int amount, Player *player);

	void setup();

	void move(int spaces, Player *player);

	std::array<std::unique_ptr<Card>, NUM_CARDS> cards; // actual cards
	
	void resolve(int position, Player* player, Game* game);
private:
	std::string jailVisitingName = "Jail/Visiting";
};

#pragma once
#include <string>
#include <array>

#include "Card.h"

class Player;

class Taxes: public Card {
public:
	Taxes(std::string name, int taxAmount);

	std::string name;
	
	int taxAmount;

	void resolve(Player* player, Game* game) override;
};


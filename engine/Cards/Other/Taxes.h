#pragma once

#include <string>
#include "../Card.h"

class Player;

class Taxes: public Card {
public:
	Taxes(std::string name, int taxAmount);
	
	std::vector<ActionResult> resolve(Player& player, Game& game) override;

private:
	int taxAmount;
};


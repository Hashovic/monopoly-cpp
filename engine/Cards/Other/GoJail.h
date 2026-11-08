#pragma once

#include <string>
#include "../Card.h"

class Player;

class GoJail: public Card {
public:
	GoJail(std::string name);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;
};

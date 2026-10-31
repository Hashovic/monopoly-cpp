#pragma once

#include <string>
#include "../Card.h"

class Player;

class GoJail: public Card {
public:
	GoJail(std::string name);

	ActionResult resolve(Player& player, Game& game) override;
};

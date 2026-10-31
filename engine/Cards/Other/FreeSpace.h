#pragma once

#include <string>
#include "../Card.h"

class Player;

class FreeSpace: public Card {
public:
	FreeSpace(std::string name);

	ActionResult resolve(Player& player, Game& game) override;
};

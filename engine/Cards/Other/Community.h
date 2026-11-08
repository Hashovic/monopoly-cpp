#pragma once
#include <string>
#include "../Card.h"

class Community: public Card {
public:
	Community(std::string name);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;
};


#pragma once
#include <string>
#include "../Card.h"

class Community: public Card {
public:
	Community(std::string name);

	void resolve(Player& player, Game& game) override;
};


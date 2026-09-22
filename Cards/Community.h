#pragma once
#include <string>
#include <array>

#include "Card.h"

class Player;

class Community: public Card {
public:
	Community(std::string name);

	std::string name;

	void resolve(Player* player) override;
};


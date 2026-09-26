#pragma once
#include <string>
#include <array>

#include "Card.h"

class Player;

class FreeSpace: public Card {
public:
	FreeSpace(std::string name);

	std::string name;

	void resolve(Player* player, Game* game) override;
};


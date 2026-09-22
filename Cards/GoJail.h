#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class GoJail: public Card {
public:
	GoJail(std::string name);

	std::string name;

	void resolve(Player* player) override;
};


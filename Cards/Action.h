#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class Action: public Card {
public:
	Action(std::string name, int boardLocation);

	std::string name;
	int boardLocation;

	void resolve(Player *player) override;
};


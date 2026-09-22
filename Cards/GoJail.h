#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class GoJail: public Card {
public:
	GoJail(std::string name, int boardLocation);

	std::string name;
	int boardLocation;

	virtual void resolve(Player* player) = 0;
};


#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class Community: public Card {
public:
	Community(std::string name, int boardLocation);

	std::string name;
	int boardLocation;

	virtual void resolve(Player* player) = 0;
};


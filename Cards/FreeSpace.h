#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class FreeSpace: public Card {
public:
	FreeSpace(std::string name, int boardLocation);

	std::string name;
	int boardLocation;

	virtual void resolve(Player* player) = 0;
};


#pragma once
#include <string>
#include <array>

#include "Card.h"

#define MAX_HOUSES 5

class Player;

class Taxes: public Card {
public:
	Taxes(std::string name, int boardLocation, int taxAmount);

	std::string name;
	int boardLocation;
	
	int taxAmount;

	virtual void resolve(Player* player) = 0;
};


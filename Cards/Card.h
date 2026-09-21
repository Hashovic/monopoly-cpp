#pragma once
#include <string>
#include <array>

#define MAX_HOUSES 5

class Player;

class Card {
public:
	Card(std::string name, int boardLocation);

	std::string name;
	int boardLocation;

	virtual void resolve(Player* player) = 0;
};


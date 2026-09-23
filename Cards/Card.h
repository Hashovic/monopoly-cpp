#pragma once
#include <string>
#include <array>

class Player;

class Card {
public:
	Card(std::string name);

	std::string name;

	virtual void resolve(Player* player) = 0;

	virtual ~Card() = default;
};


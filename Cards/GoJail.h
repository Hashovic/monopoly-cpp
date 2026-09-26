#pragma once
#include <string>
#include <array>

#include "Card.h"

class Player;

class GoJail: public Card {
public:
	GoJail(std::string name);

	std::string name;

	void setJailSpace(int position);

	void resolve(Player* player, Game* game) override;

private:
	int jailSpace;
};


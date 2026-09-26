#pragma once
#include <string>
#include <array>
#include "../Constants.h"

class Player;
class Game;

class Card {
public:
	Card(std::string name);

	std::string name;

	virtual void resolve(Player* player, Game* game) = 0;

	virtual ~Card() = default;
};


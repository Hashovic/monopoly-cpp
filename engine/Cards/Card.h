#pragma once
#include <string>
#include "../ActionResult.h"

class Player;
class Game;

class Card {
public:
	Card(std::string name);

	std::string getName();

	virtual ~Card() = default;
	virtual std::vector<ActionResult> resolve(Player& player, Game& game) = 0;

private:
	std::string name;
};

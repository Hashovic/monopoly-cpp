#pragma once
#include <string>

class Player;
class Game;

class Card {
public:
	Card(std::string name);

	std::string getName();

	virtual ~Card() = default;
	virtual void resolve(Player& player, Game& game) = 0;

private:
	std::string name;
};

#pragma once
#include <string>

#include "../Constants.h"

class Player;
class Game;

class CommunityItem {
public:
	CommunityItem(std::string title);

	std::string title;

	virtual std::string makeDescription();

	virtual void resolve(Player* player, Game* game) = 0;
};


#pragma once
#include <string>

#include "../Constants.h"

class Player;
class Game;

class CommunityItem {
public:
	CommunityItem(std::string title);

	std::string getTitle();

	virtual void resolve(Player* player, Game* game) = 0;

	virtual ~CommunityItem() = default;

private:
	std::string title;
};


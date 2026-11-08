#pragma once
#include <string>
#include "../ActionResult.h"

class Player;
class Game;

class CommunityItem {
public:
	CommunityItem(std::string desc);

	std::string getDesc();

	virtual std::vector<ActionResult> resolve(Player& player, Game& game) = 0;
	virtual ~CommunityItem() = default;

private:
	std::string desc;
};


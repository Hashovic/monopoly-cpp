#pragma once
#include <string>
#include <format>
#include "../ActionResult.h"

class Player;
class Game;

class CommunityItem {
public:
	CommunityItem(std::string desc);

	std::string getDesc();

	virtual ActionResult resolve(Player& player, Game& game) = 0;
	virtual ~CommunityItem() = default;

private:
	std::string desc;
};


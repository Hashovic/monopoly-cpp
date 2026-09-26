#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityPerHouse: public CommunityItem {
public:
	CommunityPerHouse(std::string title, int amount);

	std::string title;
	int amount;

	std::string makeDescription() override;

	void resolve(Player* player, Game* game) override;
};


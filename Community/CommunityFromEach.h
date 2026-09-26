#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityFromEach: public CommunityItem {
public:
	CommunityFromEach(std::string title, int amount);

	std::string title;
	int amount;

	std::string makeDescription() override;

	void resolve(Player* player, Game* game) override;
};


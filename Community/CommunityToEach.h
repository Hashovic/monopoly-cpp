#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityToEach: public CommunityItem {
public:
	CommunityToEach(std::string title, int amount);

	std::string title;
	int amount;

	std::string makeDescription() override;

	void resolve(Player* player, Game* game) override;
};


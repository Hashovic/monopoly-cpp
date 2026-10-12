#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityFromEach: public CommunityItem {
public:
	CommunityFromEach(std::string title, std::string desc, int amount);

	int amount;

	void resolve(Player* player, Game* game) override;
};


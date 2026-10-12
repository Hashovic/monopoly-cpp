#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityToEach: public CommunityItem {
public:
	CommunityToEach(std::string title, std::string desc, int amount);

	int amount;

	void resolve(Player* player, Game* game) override;
};


#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityGoJail: public CommunityItem {
public:
	CommunityGoJail(std::string desc);

	void resolve(Player* player, Game* game) override;
};


#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityMoveBack: public CommunityItem {
public:
	CommunityMoveBack(std::string desc, int spaces);

	int spaces;

	void resolve(Player* player, Game* game) override;
};


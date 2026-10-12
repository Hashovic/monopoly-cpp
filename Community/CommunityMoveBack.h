#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityMoveBack: public CommunityItem {
public:
	CommunityMoveBack(std::string title, std::string desc, int location);

	int spaces;

	void resolve(Player* player, Game* game) override;
};


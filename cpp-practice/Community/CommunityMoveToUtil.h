#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityMoveToUtil: public CommunityItem {
public:
	CommunityMoveToUtil(std::string desc);

	void resolve(Player* player, Game* game) override;
};


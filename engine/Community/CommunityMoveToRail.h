#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityMoveToRail: public CommunityItem {
public:
	CommunityMoveToRail(std::string desc);

	ActionResult resolve(Player& player, Game& game) override;
};



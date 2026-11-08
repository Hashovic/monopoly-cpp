#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityMoveToUtil: public CommunityItem {
public:
	CommunityMoveToUtil(std::string desc);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;
};



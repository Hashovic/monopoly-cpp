#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityGoJail: public CommunityItem {
public:
	CommunityGoJail(std::string desc);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;
};



#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityGetOut: public CommunityItem {
public:
	CommunityGetOut(std::string desc);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;
};



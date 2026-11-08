#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityMoveTo: public CommunityItem {
public:
	CommunityMoveTo(std::string desc, int location);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;

private:
	int location;
};



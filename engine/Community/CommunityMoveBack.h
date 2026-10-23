#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityMoveBack: public CommunityItem {
public:
	CommunityMoveBack(std::string desc, int spaces);

	void resolve(Player& player, Game& game) override;

private:
	int spaces;
};



#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityGoJail: public CommunityItem {
public:
	CommunityGoJail(std::string title, std::string desc, int location);

	int location;

	void resolve(Player* player, Game* game) override;
};


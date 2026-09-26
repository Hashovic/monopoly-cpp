#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityMoveTo: public CommunityItem {
public:
	CommunityMoveTo(std::string title, int location);

	std::string title;
	int location;

	std::string makeDescription() override;

	void resolve(Player* player, Game* game) override;
};


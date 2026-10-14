#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityGetOut: public CommunityItem {
public:
	CommunityGetOut(std::string desc);

	void resolve(Player* player, Game* game) override;
};


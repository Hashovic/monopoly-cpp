#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityCollect: public CommunityItem {
public:
	CommunityCollect(std::string title, int amount);

	std::string title;
	int amount;

	std::string makeDescription() override;

	void resolve(Player* player, Game* game) override;
};


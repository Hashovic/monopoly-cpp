#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityPay: public CommunityItem {
public:
	CommunityPay(std::string title, int amount);

	std::string title;
	int amount;

	std::string makeDescription() override;

	void resolve(Player* player, Game* game) override;
};


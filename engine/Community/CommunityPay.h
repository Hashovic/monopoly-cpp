#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityPay: public CommunityItem {
public:
	CommunityPay(std::string desc, int amount);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;

private:
	int amount;
};



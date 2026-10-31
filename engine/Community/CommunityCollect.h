#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityCollect: public CommunityItem {
public:
	CommunityCollect(std::string desc, int amount);

	ActionResult resolve(Player& player, Game& game) override;
private:
	int amount;
};

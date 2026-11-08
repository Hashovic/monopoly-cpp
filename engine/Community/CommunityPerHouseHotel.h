#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityPerHouseHotel: public CommunityItem {
public:
	CommunityPerHouseHotel(std::string desc, int amountHouse, int amountHotel);

	std::vector<ActionResult> resolve(Player& player, Game& game) override;

private:
	int amountHouse;
	int amountHotel;
};



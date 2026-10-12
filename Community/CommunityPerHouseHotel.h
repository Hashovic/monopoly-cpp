#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityPerHouseHotel: public CommunityItem {
public:
	CommunityPerHouseHotel(std::string title, std::string desc, int amountHouse, int amountHotel);

	void resolve(Player* player, Game* game) override;

private:
	int amountHouse;
	int amountHotel;
};


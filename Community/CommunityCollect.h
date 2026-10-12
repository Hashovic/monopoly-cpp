#pragma once
#include <string>

#include "CommunityItem.h"

class Player;

class CommunityCollect: public CommunityItem {
public:
	CommunityCollect(std::string title, std::string desc, int amount);

	void resolve(Player* player, Game* game) override;
private:
	int amount;
};


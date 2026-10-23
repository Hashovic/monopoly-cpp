#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityFromEach: public CommunityItem {
public:
	CommunityFromEach(std::string desc, int amount);

	void resolve(Player& player, Game& game) override;

private:
	int amount;
};



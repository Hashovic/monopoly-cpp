#pragma once
#include <string>

#include "CommunityItem.h"

class CommunityToEach: public CommunityItem {
public:
	CommunityToEach(std::string desc, int amount);


	void resolve(Player& player, Game& game) override;

private:
	int amount;
};



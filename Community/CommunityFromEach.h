#pragma once
#include <string>

#include "CommunityItem.h"

#define MAX_HOUSES 5

class Player;

class CommunityFromEach: public CommunityItem {
public:
	CommunityFromEach(std::string title, int amount);

	std::string title;
	int amount;

	std::string makeDescription() override;

	void resolve(Player* player) override;
};


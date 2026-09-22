#pragma once
#include <string>

#include "CommunityItem.h"

#define MAX_HOUSES 5

class Player;

class Sample: public CommunityItem {
public:
	Sample(std::string title);

	std::string title;

	std::string makeDescription() override;

	void resolve(Player* player) override;
};


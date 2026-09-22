#pragma once
#include <string>

#define MAX_HOUSES 5

class Player;

class CommunityItem {
public:
	CommunityItem(std::string title);

	std::string title;

	virtual std::string makeDescription();

	virtual void resolve(Player* player) = 0;
};


#pragma once
#include <string>
#include "../Community/CommunityItem.h"

#include "Card.h"

class Player;

class Community: public Card {
public:
	Community(std::string name);

	void resolve(Player* player, Game* game) override;
};


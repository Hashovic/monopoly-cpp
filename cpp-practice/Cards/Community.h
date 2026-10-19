#pragma once
#include <memory>
#include <string>
#include <array>
#include "../Community/CommunityItem.h"

#include "Card.h"
#include "../Constants.h"

class Player;

class Community: public Card {
public:
	Community(std::string name);

	std::string name;

	void setup();


	std::array<std::unique_ptr<CommunityItem>, NUM_COMMUNITY> communityChest;

	void resolve(Player* player, Game* game) override;
private:
	int deckPointer;
};


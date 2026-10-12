#pragma once

#include <array>
#include <vector>
#include <memory>
#include <string>
#include "Cards/Card.h"
#include "Cards/Property.h"
#include "Cards/Railroad.h"
#include "Cards/Utility.h"
#include "Community/CommunityItem.h"
#include "Constants.h"


class Player;

class Board {
public:
	Board();
	void addMoney(int amount, Player *player);
	void removeMoney(int amount, Player *player);

	void setup();

	void move(int spaces, Player *player);

	std::array<std::unique_ptr<Card>, NUM_CARDS> cards; // actual cards

	std::array<std::unique_ptr<CommunityItem>, NUM_COMMUNITY> communityChest;
	int getCommunityPointer();
	void incCommunityPointer();

	
	void resolve(int position, Player* player, Game* game);

	std::vector<Property*> getPersonalProps(Player *player);
	std::vector<Railroad*> getPersonalRails(Player *player);
	std::vector<Utility*> getPersonalUtils(Player *player);
	std::vector<RentableCard*> getPersonalTradeable(Player *player);
	std::vector<RentableCard*> getPersonal(Player *player);

	std::vector<Property*>& getColorSetCombo(int colorSetId);
	std::vector<Railroad*>& getRailroads();
	std::vector<Utility*>& getUtilities();

	int getJailSpace();

private:
	int communityPointer;
	std::string jailVisitingName = "Jail/Visiting";
	std::vector<Railroad*> railroads;
	std::vector<Utility*> utilities;
	std::vector<std::vector<Property*>> colorSetCombos;
};

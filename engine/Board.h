#pragma once

#include "Cards/Card.h"
#include <memory>
#include <array>
#include <random>
#include <vector>
#include "Constants.h"
#include "Cards/Rentable/Property.h"
#include "Cards/Rentable/Railroad.h"
#include "Cards/Rentable/Utility.h"
#include "Community/CommunityItem.h"

class Board {
public:
	Board(std::mt19937& gen);

	std::vector<ActionResult> move(int spaces, Player &player, Game& game);

	std::array<std::unique_ptr<Card>, NUM_CARDS> cards; // actual cards

	std::array<std::unique_ptr<CommunityItem>, NUM_COMMUNITY> communityChest;
	int getCommunityPointer();
	void incCommunityPointer();

	std::vector<Property*> getPersonalProps(Player* player);
	std::vector<Property*> getPersonalBuildable(Player* player);
	std::vector<Property*> getPersonalSellable(Player* player);
	std::vector<Railroad*> getPersonalRails(Player* player);
	std::vector<Utility*> getPersonalUtils(Player* player);
	std::vector<RentableCard*> getPersonalTradeable(Player* player);

	std::vector<RentableCard*> getPersonalMortgageable(Player* player);
	std::vector<RentableCard*> getPersonalUnmortgageable(Player* player);

	std::vector<RentableCard*> getPersonal(Player* player);

	std::vector<Property*>& getColorSetCombo(int colorSetId);
	std::vector<Railroad*>& getRailroads();
	std::vector<Utility*>& getUtilities();

private:
	int communityPointer;
	std::vector<Railroad*> railroads;
	std::vector<Utility*> utilities;
	std::vector<std::vector<Property*>> colorSetCombos;
};

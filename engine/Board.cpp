#include "Board.h"
#include "ActionResult.h"
#include "Cards/Other/FreeSpace.h"
#include "Cards/Other/Community.h"
#include "Cards/Other/GoJail.h"
#include "Cards/Other/Taxes.h"
#include "Cards/Rentable/Property.h"
#include "Cards/Rentable/Railroad.h"
#include "Cards/Rentable/Utility.h"
#include "Community/CommunityCollect.h"
#include "Community/CommunityFromEach.h"
#include "Community/CommunityGetOut.h"
#include "Community/CommunityGoJail.h"
#include "Community/CommunityMoveBack.h"
#include "Community/CommunityMoveTo.h"
#include "Community/CommunityMoveToRail.h"
#include "Community/CommunityMoveToUtil.h"
#include "Community/CommunityPay.h"
#include "Community/CommunityPerHouseHotel.h"
#include "Community/CommunityToEach.h"
#include "Player.h"
#include "ActionResult.h"

#include <algorithm>
#include <format>
#include <random>


Board::Board(std::mt19937& gen):
	colorSetCombos(NUM_COLOR_SETS)
{
	cards = {
		std::make_unique<FreeSpace>("Go"),
		std::make_unique<Property>("Card 01", 60, 0, 50, std::array{2, 10, 30, 90, 160, 250}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 02", 60, 0, 50, std::array{4, 20, 60, 180, 320, 450}),
		std::make_unique<Taxes>("Tax 200", 200),
		std::make_unique<Railroad>("Rail 01", 200),
		std::make_unique<Property>("Card 03", 100, 1, 50, std::array{6, 30, 90, 270, 400, 550}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 04", 100, 1, 50, std::array{6, 30, 90, 270, 400, 550}),
		std::make_unique<Property>("Card 05", 120, 1, 50, std::array{8, 40, 100, 300, 450, 600}),
		std::make_unique<FreeSpace>("Jail/Visiting"),
		std::make_unique<Property>("Card 06", 140, 2, 100, std::array{10, 50, 150, 450, 625, 750}),
		std::make_unique<Utility>("Utility 01", 150),
		std::make_unique<Property>("Card 07", 140, 2, 100, std::array{10, 50, 150, 450, 625, 750}),
		std::make_unique<Property>("Card 08", 160, 2, 100, std::array{12, 60, 180, 500, 700, 900}),
		std::make_unique<Railroad>("Rail 02", 200),
		std::make_unique<Property>("Card 09", 160, 3, 100, std::array{14, 70, 200, 550, 750, 950}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 10", 180, 3, 100, std::array{14, 70, 200, 550, 750, 950}),
		std::make_unique<Property>("Card 11", 200, 3, 100, std::array{16, 80, 220, 600, 800, 1000}),
		std::make_unique<FreeSpace>("Free Parking"),
		std::make_unique<Property>("Card 12", 220, 4, 150, std::array{18, 90, 250, 700, 875, 1050}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 13", 220, 4, 150, std::array{18, 90, 250, 700, 875, 1050}),
		std::make_unique<Property>("Card 14", 240, 4, 150, std::array{20, 100, 300, 750, 925, 1100}),
		std::make_unique<Railroad>("Rail 03", 200),
		std::make_unique<Property>("Card 15", 260, 5, 150, std::array{22, 110, 330, 800, 975, 1150}),
		std::make_unique<Property>("Card 16", 260, 5, 150, std::array{22, 110, 330, 800, 975, 1150}),
		std::make_unique<Utility>("Utility 02", 150),
		std::make_unique<Property>("Card 17", 280, 5, 150, std::array{24, 120, 360, 850, 1025, 1200}),
		std::make_unique<GoJail>("Go To Jail!"),
		std::make_unique<Property>("Card 18", 300, 6, 200, std::array{26, 130, 390, 900, 1100, 1275}),
		std::make_unique<Property>("Card 19", 300, 6, 200, std::array{26, 130, 390, 900, 1100, 1275}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 20", 320, 6, 200, std::array{28, 150, 450, 1000, 1200, 1400}),
		std::make_unique<Railroad>("Rail 04", 200),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 21", 350, 7, 200, std::array{35, 175, 500, 1100, 1300, 1500}),
		std::make_unique<Taxes>("Tax 100", 100),
		std::make_unique<Property>("Card 22", 400, 7, 200, std::array{50, 200, 600, 1400, 1700, 2000}),
	};

	// Creates references for multi-card checks
	// Dynamic cast downcasts card to actual type (Parent -> Child)
	
	for(std::unique_ptr<Card>& card: cards){
		Property* prop = dynamic_cast<Property*>(card.get());
		Railroad* railroad = dynamic_cast<Railroad*>(card.get());
		Utility* utility = dynamic_cast<Utility*>(card.get());

		if(prop) colorSetCombos[prop->getColorSetId()].push_back(prop);
		else if(railroad) railroads.push_back(railroad);
		else if(utility) utilities.push_back(utility);
	}

	communityChest = {
		std::make_unique<CommunityMoveToRail>("Funny Msg 1!"),
		std::make_unique<CommunityMoveToRail>("Funny Msg 2!"),
		std::make_unique<CommunityMoveToUtil>("Funny Msg 3!"),
		std::make_unique<CommunityPerHouseHotel>("Funny Msg 4!", 25, 100),
		std::make_unique<CommunityPerHouseHotel>("Funny Msg 5!", 40, 115),
		std::make_unique<CommunityToEach>("Funny Msg 6!", 50),
		std::make_unique<CommunityFromEach>("Funny Msg 7!", 10),
		std::make_unique<CommunityCollect>("Funny Msg 8!", 50),
		std::make_unique<CommunityCollect>("Funny Msg 9!", 100),
		std::make_unique<CommunityCollect>("Funny Msg 10!", 150),
		std::make_unique<CommunityCollect>("Funny Msg 11!", 100),
		std::make_unique<CommunityCollect>("Funny Msg 12!", 25),
		std::make_unique<CommunityCollect>("Funny Msg 13!", 20),
		std::make_unique<CommunityCollect>("Funny Msg 14!", 200),
		std::make_unique<CommunityCollect>("Funny Msg 15!", 10),
		std::make_unique<CommunityCollect>("Funny Msg 16!", 100),
		std::make_unique<CommunityCollect>("Funny Msg 17!", 50),
		std::make_unique<CommunityPay>("Funny Msg 18!", 15),
		std::make_unique<CommunityPay>("Funny Msg 19!", 50),
		std::make_unique<CommunityPay>("Funny Msg 20!", 100),
		std::make_unique<CommunityPay>("Funny Msg 21!", 50),
		std::make_unique<CommunityMoveTo>("Funny Msg 22!", 0),
		std::make_unique<CommunityMoveTo>("Funny Msg 23!", 0),
		std::make_unique<CommunityMoveTo>("Funny Msg 24!", NUM_CARDS-1),
		std::make_unique<CommunityMoveBack>("Funny Msg 25!", 3),
		std::make_unique<CommunityGoJail>("Funny Msg 26!"),
		std::make_unique<CommunityGoJail>("Funny Msg 27!"),
		std::make_unique<CommunityGetOut>("Funny Msg 28!"),
		std::make_unique<CommunityGetOut>("Funny Msg 29!"),
		std::make_unique<CommunityMoveTo>("Funny Msg 30!", JAIL_VISITING+1),
		std::make_unique<CommunityMoveTo>("Funny Msg 31!", FIRST_RR),
		std::make_unique<CommunityMoveTo>("Funny Msg 32!", ILLINOIS),
	};

	std::shuffle(communityChest.begin(), communityChest.end(), gen);
	communityPointer = 0;
}

std::vector<ActionResult> Board::move(int spaces, Player& player, Game& game){
	int loc = player.getLocation();
	loc += spaces;
	std::vector<ActionResult> ar;
	std::vector<ActionResult> ar2;

	if(loc >= NUM_CARDS){
		loc %= NUM_CARDS;
		player.addMoney(GO_MONEY);
		ar.push_back({std::format("passed GO and collected {}", GO_MONEY)});

	}

	player.moveTo(loc);

	ar.push_back({
		std::format("landed on {}", cards[player.getLocation()]->getName())
	});
 	ar2 = cards[player.getLocation()]->resolve(player, game);

	ar.insert(ar.end(), ar2.begin(), ar2.end());

	return ar;
}


std::vector<Property*> Board::getPersonalProps(Player* player){
	std::vector<Property*> personal;

	for(std::unique_ptr<Card>& card: cards){
		Property* prop = dynamic_cast<Property*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			personal.push_back(prop);
		}
	}

	return personal;
}

std::vector<Railroad*> Board::getPersonalRails(Player* player){
	std::vector<Railroad*> personal;

	for(std::unique_ptr<Card>& card: cards){
		Railroad* prop = dynamic_cast<Railroad*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			personal.push_back(prop);
		}
	}

	return personal;
}

std::vector<Utility*> Board::getPersonalUtils(Player* player){
	std::vector<Utility*> personal;

	for(std::unique_ptr<Card>& card: cards){
		Utility* prop = dynamic_cast<Utility*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			personal.push_back(prop);
		}
	}

	return personal;
}

std::vector<RentableCard*> Board::getPersonalTradeable(Player* player){
	std::vector<RentableCard*> personal;

	for(std::unique_ptr<Card>& card: cards){
		RentableCard* prop = dynamic_cast<RentableCard*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			Property* isProperty = dynamic_cast<Property*>(card.get());
			if(isProperty){
				if(isProperty->getNumHouses() == 0) personal.push_back(prop);
			}
			else personal.push_back(prop);
		}
	}

	return personal;
}


std::vector<Property*> Board::getPersonalBuildable(Player* player){
	std::vector<Property*> props = getPersonalProps(player);
	std::vector<Property*> buildable;

	for(Property* prop: props){
		int propNumHouses = prop->getNumHouses();

		// Does it have a colorset or max number of houses?
		if(prop->checkIsColorSet() && propNumHouses < MAX_HOUSES){
			std::vector<Property*>& colorCombo = getColorSetCombo(prop->getColorSetId());
			int leastNumHouses = colorCombo[0]->getNumHouses();
			bool hasMortgagedProp = false;

			// Does any card in the colorset have more houses than it
			// if not, then add it to buildable
			for(Property* colorProp: colorCombo){
				int numHouses = colorProp->getNumHouses();
				if(numHouses < leastNumHouses) leastNumHouses = numHouses;
				if(colorProp->getMortgageStatus()) hasMortgagedProp = true;
			}

			if(propNumHouses <= leastNumHouses && !hasMortgagedProp) buildable.push_back(prop);
		}
	}

	return buildable;
}

std::vector<Property*> Board::getPersonalSellable(Player* player){
	std::vector<Property*> props = getPersonalProps(player);
	std::vector<Property*> sellable;

	for(Property* prop: props){
		int propNumHouses = prop->getNumHouses();

		// Are there any houses on the property
		if(propNumHouses > 0){
			std::vector<Property*>& colorCombo = getColorSetCombo(prop->getColorSetId());
			int maxNumHouses = colorCombo[0]->getNumHouses();

			// Does any card in the colorset have less houses than it
			// if not, then add it to sellable
			for(Property* colorProp: colorCombo){
				int numHouses = colorProp->getNumHouses();
				if(numHouses > maxNumHouses) maxNumHouses = numHouses;
			}

			if(propNumHouses >= maxNumHouses) sellable.push_back(prop);
		}
	}

	return sellable;
}

std::vector<RentableCard*> Board::getPersonalMortgageable(Player* player){
	std::vector<Property*> props = getPersonalProps(player);
	std::vector<Railroad*> rails = getPersonalRails(player);
	std::vector<Utility*> utils = getPersonalUtils(player);

	std::vector<RentableCard*> mortgageable;

	for(Property* prop: props){
		// not mortgaged?
		if(!prop->getMortgageStatus()){
			std::vector<Property*>& colorCombo = getColorSetCombo(prop->getColorSetId());
			bool setHasHouse = false;
			for(Property* colorProp: colorCombo){
				// prop in set has a house?
				if(colorProp->getNumHouses() > 0) setHasHouse = true;
			}

			if(!setHasHouse) mortgageable.push_back(prop);
		}
	}

	// Add railroads to mortgageable
	for(Railroad* rail: rails){
		if(!rail->getMortgageStatus()) mortgageable.push_back(rail);
	}

	// Add utilities to mortgageable
	for(Utility* util: utils) {
		if(!util->getMortgageStatus()) mortgageable.push_back(util);
	}

	return mortgageable;
}

std::vector<RentableCard*> Board::getPersonalUnmortgageable(Player* player){
	std::vector<RentableCard*> personal = getPersonal(player);
	std::vector<RentableCard*> unmortgageable;

	for(RentableCard* card: personal){
		if(card->getMortgageStatus()) unmortgageable.push_back(card);
	}
	
	return unmortgageable;
}

std::vector<RentableCard*> Board::getPersonal(Player* player){
	std::vector<RentableCard*> personal;

	for(std::unique_ptr<Card>& card: cards){
		RentableCard* prop = dynamic_cast<RentableCard*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player) personal.push_back(prop);
	}

	return personal;
}

std::vector<Property*>& Board::getColorSetCombo(int colorSetId){
	return colorSetCombos[colorSetId];
}

std::vector<Railroad*>& Board::getRailroads(){
	return railroads;
}

std::vector<Utility*>& Board::getUtilities(){
	return utilities;
}

int Board::getCommunityPointer(){
	return communityPointer;
}
void Board::incCommunityPointer(){
	communityPointer += 1;
}

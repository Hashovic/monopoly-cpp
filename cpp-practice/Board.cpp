#include "Board.h"
#include "Cards/Property.h"
#include "Cards/Community.h"
#include "Cards/FreeSpace.h"
#include "Cards/GoJail.h"
#include "Cards/Railroad.h"
#include "Cards/RentableCard.h"
#include "Cards/Taxes.h"
#include "Cards/Utility.h"
#include "Community/CommunityCollect.h"
#include "Community/CommunityFromEach.h"
#include "Community/CommunityGetOut.h"
#include "Community/CommunityGoJail.h"
#include "Community/CommunityItem.h"
#include "Community/CommunityMoveBack.h"
#include "Community/CommunityMoveTo.h"
#include "Community/CommunityMoveToRail.h"
#include "Community/CommunityMoveToUtil.h"
#include "Community/CommunityPay.h"
#include "Community/CommunityPerHouseHotel.h"
#include "Community/CommunityToEach.h"
#include "Constants.h"
#include "Player.h"
#include <memory>
#include <array>
#include <vector>
#include <random>
#include <algorithm>
#include <iostream>

Board::Board()
	:colorSetCombos(NUM_COLOR_SETS)
{}

// unique_ptr used here to allow for a lifetime outside scope and for automatic mem management
void Board::setup(){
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
		std::make_unique<FreeSpace>(jailVisitingName),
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

	/*
	 * Here the declaration inside of the if statement checks all the cards for the GoJail Card
	 * (only one exists) and assigns it to a variable goJailCard. A freespace for visiting jail
	 * is then assigned to the goJailCard by finding the freeSpace with the name of the visiting
	 * jail card.
	 *
	 * DYNAMIC_CAST: https://www.geeksforgeeks.org/cpp/dynamic-_cast-in-cpp/
	 *
	 * std::unique_ptr get method returns a pointer to the object(or null)
	 *
	 * */

	GoJail* goJailCard;

	for(std::unique_ptr<Card> &card: cards){
		goJailCard = dynamic_cast<GoJail*>(card.get());
		if(goJailCard) break;
	}

	if(goJailCard) goJailCard->setJailSpace(getJailSpace());

	Property* prop;
	Railroad* railroad;
	Utility* utility;

	// Creates references for multi-card checks
	// Dynamic cast downcasts card to actual type
	
	for(std::unique_ptr<Card>& card: cards){
		prop = dynamic_cast<Property*>(card.get());
		railroad = dynamic_cast<Railroad*>(card.get());
		utility = dynamic_cast<Utility*>(card.get());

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
		std::make_unique<CommunityMoveTo>("Funny Msg 24!", cards.size()-1),
		std::make_unique<CommunityMoveBack>("Funny Msg 25!", 3),
		std::make_unique<CommunityGoJail>("Funny Msg 26!"),
		std::make_unique<CommunityGoJail>("Funny Msg 27!"),
		std::make_unique<CommunityGetOut>("Funny Msg 28!"),
		std::make_unique<CommunityGetOut>("Funny Msg 29!"),
		std::make_unique<CommunityMoveTo>("Funny Msg 30!", getJailSpace()+1),
		std::make_unique<CommunityMoveTo>("Funny Msg 31!", 5),
		std::make_unique<CommunityMoveTo>("Funny Msg 32!", 24),
	};

	// https://en.cppreference.com/cpp/algorithm/random_shuffle
	std::random_device rd;
	std::mt19937 gen(rd());

	std::shuffle(communityChest.begin(), communityChest.end(), gen);
	communityPointer = 0;
}

int Board::getCommunityPointer(){
	return communityPointer;
}

void Board::incCommunityPointer(){
	communityPointer++;
}

std::vector<Property*>& Board::getColorSetCombo(int colorSetId){
	return colorSetCombos[colorSetId];
}

std::vector<Property*> Board::getPersonalProps(Player *player){
	std::vector<Property*> personal;

	for(std::unique_ptr<Card>& card: cards){
		Property* prop = dynamic_cast<Property*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			personal.push_back(prop);
		}
	}

	return personal;
}

std::vector<Railroad*> Board::getPersonalRails(Player *player){
	std::vector<Railroad*> personal;

	for(std::unique_ptr<Card>& card: cards){
		Railroad* prop = dynamic_cast<Railroad*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			personal.push_back(prop);
		}
	}

	return personal;
}

std::vector<Utility*> Board::getPersonalUtils(Player *player){
	std::vector<Utility*> personal;

	for(std::unique_ptr<Card>& card: cards){
		Utility* prop = dynamic_cast<Utility*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player){
			personal.push_back(prop);
		}
	}

	return personal;
}

std::vector<RentableCard*> Board::getPersonalTradeable(Player *player){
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

std::vector<RentableCard*> Board::getPersonal(Player *player){
	std::vector<RentableCard*> personal;

	for(std::unique_ptr<Card>& card: cards){
		RentableCard* prop = dynamic_cast<RentableCard*>(card.get());

		if(prop != nullptr && prop->whoOwnsMe() == player) personal.push_back(prop);
	}

	return personal;
}

void Board::addMoney(int amount, Player *player){
	player->addMoney(amount);
}

int Board::getJailSpace(){
	FreeSpace* freeSpace;

	for(int i = 0; i < cards.size(); i++){
		// Checks whether card is a pointer to a FreeSpace Card
		freeSpace = dynamic_cast<FreeSpace*>(cards[i].get());

		// Is it not nullptr?
		if(freeSpace){
			// Does it have the jailVisitingName?
			if(freeSpace->getName() == jailVisitingName){
				return i;
			}
		}
	}
	return -1;
}

void Board::removeMoney(int amount, Player *player){
	player->removeMoney(amount);
}

std::vector<Railroad*>& Board::getRailroads(){
	return railroads;
}

std::vector<Utility*>& Board::getUtilities(){
	return utilities;
}

void Board::move(int spaces, Player& player, Game& game){
	int loc = player.getLocation();
	loc += spaces;

	if(loc >= NUM_CARDS){
		loc %= NUM_CARDS;
		std::cout << "You passed GO!\n";
		player.addMoney(GO_MONEY);
	}

	player.moveTo(loc);

	std::cout << "You are now at position: " << loc << "\n";

	cards[player.getLocation()]->resolve(&player, &game);
}

#include "Board.h"
#include "Cards/Property.h"
#include "Cards/Community.h"
#include "Cards/FreeSpace.h"
#include "Cards/GoJail.h"
#include "Cards/Railroad.h"
#include "Cards/Taxes.h"
#include "Cards/Utility.h"
#include "Constants.h"
#include "Player.h"
#include <memory>
#include <array>
#include <vector>
#include <print>

Board::Board()
	:colorSetCombos(NUM_COLOR_SETS)
{}

// unique_ptr used here to allow for a lifetime outside scope and for automatic mem management
void Board::setup(){
	cards = {
		std::make_unique<FreeSpace>("Go"),
		std::make_unique<Property>("Card 01:0", 100, 0, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 02:0", 100, 0, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Taxes>("Tax 200", 200),
		std::make_unique<Railroad>("Rail 01", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Property>("Card 03:1", 100, 1, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 04:1", 100, 1, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 05:1", 100, 1, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<FreeSpace>(jailVisitingName),
		std::make_unique<Property>("Card 06:2", 100, 2, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Utility>("Utility 01", 150, std::array{4, 10}),
		std::make_unique<Property>("Card 07:2", 100, 2, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 08:2", 100, 2, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Railroad>("Rail 02", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Property>("Card 09:3", 100, 3, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 10:3", 100, 3, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 11:3", 100, 3, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<FreeSpace>("Free Parking"),
		std::make_unique<Property>("Card 12:4", 100, 4, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 13:4", 100, 4, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 14:4", 100, 4, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Railroad>("Rail 03", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Property>("Card 15:5", 100, 5, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 16:5", 100, 5, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Utility>("Utility 02", 150, std::array{4, 10}),
		std::make_unique<Property>("Card 17:5", 100, 5, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<GoJail>("Go To Jail!"),
		std::make_unique<Property>("Card 18:6", 100, 6, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 19:6", 100, 6, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 20:6", 100, 6, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Railroad>("Rail 04", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 21:7", 100, 7, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Taxes>("Tax 100", 100),
		std::make_unique<Property>("Card 22:7", 100, 7, 50, std::array{10, 20, 30, 40, 50}),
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
	

	FreeSpace* freeSpace;

	for(int i = 0; i < cards.size(); i++){
		// Checks whether card is a pointer to a FreeSpace Card
		freeSpace = dynamic_cast<FreeSpace*>(cards[i].get());

		// Is it not nullptr?
		if(freeSpace){
			// Does it have the jailVisitingName?
			if(freeSpace->getName() == jailVisitingName){
				goJailCard->setJailSpace(i);
				break;
			}
		}
	}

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

void Board::addMoney(int amount, Player *player){
	player->addMoney(amount);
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

void Board::display(){
}

void Board::move(int spaces, Player *player){
	int loc = player->getLocation();
	loc += spaces;
	loc %= NUM_CARDS;
	player->moveTo(loc);
}

void Board::resolve(int pos, Player *player, Game *game){
	cards[pos]->resolve(player, game);
}

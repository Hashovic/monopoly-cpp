#include "Board.h"
#include "Cards/Property.h"
#include "Cards/Community.h"
#include "Cards/FreeSpace.h"
#include "Cards/GoJail.h"
#include "Cards/Railroad.h"
#include "Cards/Taxes.h"
#include "Cards/Utility.h"
#include "Player.h"
#include <memory>
#include <array>

Board::Board(){}

void Board::setup(){
	cards = {
		std::make_unique<FreeSpace>("Go"),
		std::make_unique<Property>("Card 01:0", 0, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 02:0", 0, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Taxes>("Tax 200", 200),
		std::make_unique<Railroad>("Rail 01", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Property>("Card 03:1", 1, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 04:1", 1, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 05:1", 1, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<FreeSpace>(jailVisitingName),
		std::make_unique<Property>("Card 06:2", 2, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Utility>("Utility 01", 150, std::array{4, 10}),
		std::make_unique<Property>("Card 07:2", 2, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 08:2", 2, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Railroad>("Rail 02", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Property>("Card 09:3", 3, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 10:3", 3, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 11:3", 3, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<FreeSpace>("Free Parking"),
		std::make_unique<Property>("Card 12:4", 4, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 13:4", 4, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 14:4", 4, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Railroad>("Rail 03", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Property>("Card 15:5", 5, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 16:5", 5, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Utility>("Utility 02", 150, std::array{4, 10}),
		std::make_unique<Property>("Card 17:5", 5, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<GoJail>("Go To Jail!"),
		std::make_unique<Property>("Card 18:6", 6, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Property>("Card 19:6", 6, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Community>("Community Chest"),
		std::make_unique<Property>("Card 20:6", 6, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Railroad>("Rail 04", 200, std::array{25, 50, 100, 200}),
		std::make_unique<Community>("Chance"),
		std::make_unique<Property>("Card 21:7", 7, 100, 50, std::array{10, 20, 30, 40, 50}),
		std::make_unique<Taxes>("Tax 100", 100),
		std::make_unique<Property>("Card 22:7", 7, 100, 50, std::array{10, 20, 30, 40, 50}),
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

	for(int i = 0; i < cards.size(); i++){
		// Checks whether card is a pointer to a FreeSpace Card
		FreeSpace* freeSpace = dynamic_cast<FreeSpace*>(cards[i].get());

		// Is it not nullptr?
		if(!freeSpace){
			// Does it have the jailVisitingName?
			if(freeSpace->name == jailVisitingName){
				goJailCard->setJailSpace(i);
			}
		}
	}
}

void Board::addMoney(int amount, Player *player){
	player->addMoney(amount);
}

void Board::removeMoney(int amount, Player *player){
	player->removeMoney(amount);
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

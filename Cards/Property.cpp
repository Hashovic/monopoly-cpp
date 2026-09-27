#include "Property.h"
#include "../Player.h"
#include <iostream>
#include <string>

#include "../Board.h"
#include "../Game.h"
#include "RentableCard.h"

Property::Property(
	std::string name,
	int price,
	int colorSetId,
	int pricePerHouse,
	std::array<int, MAX_HOUSES> rent
):
	RentableCard(name, price),
	colorSetId(colorSetId),
	pricePerHouse(pricePerHouse),
	rent(rent)
{}

void Property::addHouse(){
	if(numHouses < MAX_HOUSES){
		whoOwnsMe()->removeMoney(pricePerHouse);
		numHouses += 1;
	}
}

void Property::removeHouse(){
	if(numHouses > 0){
		whoOwnsMe()->addMoney(pricePerHouse/2);
		numHouses -= 1;
	}
}

bool Property::checkIsColorSet(){
	return isColorSet;
}

void Property::updateColorSetStatus(Game &game){
	Board& board = game.getBoard();
	std::vector<Property*>& colorSet = board.getColorSetCombo(colorSetId);

	for(Property* propPtr : colorSet){
		if (this == propPtr) continue;
		if (whoOwnsMe() == nullptr || propPtr->whoOwnsMe() != whoOwnsMe()){
			isColorSet = false;
			return;
		}
	}

	isColorSet = true;
}

void Property::resolve(Player *player, Game *game){
	Player *owner = whoOwnsMe();
	int price = getPrice();
	std::string name = getName();
	bool isMortgaged = getMortgageStatus();

	if(!owner){
		bool selected = false;
		std::string choice;
		do {
			std::cout << "Would you like to (P)URCHASE or (A)UCTION "<< getName() << ": ";
			std::getline(std::cin, choice);

			if(choice == "P" || choice == "p") {
				std::cout << "Purchasing " << name << " for " << price << "...\n";
				selected = true;
				player->removeMoney(price);
				changeOwnershipTo(player);
				updateColorSetStatus(*game);
			}
			else if(choice == "A" || choice == "a"){
				selected = true;
				std::cout << "\n<><> Auction Time <><>\n";

				game->runAuction(*this);
			}
		} while(!selected);
	}
	else {
		if(owner == player){
			std::cout << "Looks like you landed on your own card!\n";
		}
		else if(isMortgaged){
			std::cout << "This property has been mortgaged.\n";
		}
		// Will occur if you landed on opponent property
		else {
			if(isColorSet && numHouses == 0){
				player->giveMoneyTo(rent[0]*2, *owner);
			}
			else {
				player->giveMoneyTo(rent[numHouses], *owner);
			}
		}
	}
	return;
}

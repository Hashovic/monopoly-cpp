#include "Property.h"
#include "../Player.h"
#include <iostream>
#include <string>

#include "../Board.h"
#include "../Game.h"

Property::Property(
	std::string name,
	int colorSetId,
	int price,
	int pricePerHouse,
	std::array<int, MAX_HOUSES> rent
):
	Card(name),
	colorSetId(colorSetId),
	price(price),
	pricePerHouse(pricePerHouse),
	rent(rent)
{}

void Property::addHouse(){
	if(numHouses < MAX_HOUSES){
		owner->removeMoney(pricePerHouse);
		numHouses += 1;
	}
}

void Property::removeHouse(){
	if(numHouses > 0){
		owner->addMoney(pricePerHouse/2);
		numHouses -= 1;
	}
}

int Property::getMortgageValue(){
	return price/2;
}

int Property::getUnmortgageValue(){
	return 1.1*price/2;
}

void Property::mortgage(){
	if(!isMortgaged){
		owner->addMoney(getMortgageValue());
		isMortgaged = true;
	}
}

void Property::unmortgage(){
	if(isMortgaged){
		owner->removeMoney(getUnmortgageValue());
		isMortgaged = false;
	}
}

void Property::changeOwnershipTo(Player *player){
	owner = player;
}

Player* Property::whoOwnsMe(){
	return owner;
}

bool Property::checkIsColorSet(){
	return isColorSet;
}

void Property::updateColorSetStatus(Game &game){
	Board& board = game.getBoard();
	std::vector<Property*>& colorSet = board.getColorSetCombo(colorSetId);

	for(Property* propPtr : colorSet){
		if (this == propPtr) continue;
		if (owner == nullptr || propPtr->whoOwnsMe() != owner){
			isColorSet = false;
			return;
		}
	}

	isColorSet = true;
}

void Property::resolve(Player *player, Game *game){
	if(!owner){
		bool selected = false;
		std::string choice;
		do {
			std::cout << "Would you like to (P)URCHASE or (A)UCTION this property: ";
			std::getline(std::cin, choice);

			if(choice == "P" || choice == "p") {
				std::cout << "Purchasing " << name << " for " << price << "...\n";
				selected = true;
				player->removeMoney(price);
				owner = player;
			}
			else if(choice == "A" || choice == "a"){
				selected = true;
				// TO BE IMPLEMENTED
				std::cout << "\nAuction (Not Yet Implemented)\n";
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

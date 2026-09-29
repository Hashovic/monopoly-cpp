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
	if(!isColorSet) std::cout << "You need a color set before performing this action\n";
	else if(numHouses < MAX_HOUSES){
		whoOwnsMe()->removeMoney(pricePerHouse);
		numHouses += 1;
		std::cout << "Adding house...\n";
	}
	else {
		std::cout << "You already have the max of " << numHouses << " houses.\n";
	}
}

void Property::sellHouse(){
	if(numHouses > 0){
		whoOwnsMe()->addMoney(pricePerHouse/2);
		numHouses -= 1;
		std::cout << "Removing house...\n";
	}
	else {
		std::cout << "You don't have any houses on this property!\n";
	}
}

int Property::getNumHouses(){
	return numHouses;
}

int Property::getColorSetId(){
	return colorSetId;
}

bool Property::checkIsColorSet(){
	return isColorSet;
}

void Property::setColorSetStatus(bool status){
	isColorSet = status;
}

void Property::updateColorSetStatus(Game &game){
	Board& board = game.getBoard();
	std::vector<Property*>& colorSet = board.getColorSetCombo(colorSetId);
	Player* cardOwner = whoOwnsMe();
	bool hasEntireSet = (cardOwner != nullptr);

	for(Property* propPtr : colorSet){
		if (propPtr->whoOwnsMe() != cardOwner){
			hasEntireSet = false;
		}
	}

	for(Property* propPtr: colorSet){
		propPtr->setColorSetStatus(hasEntireSet);
	}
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
			std::cout << "Would you like to (P)urchase or (A)uction "<< getName() << ": ";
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
			std::cout << "You landed on " << owner->name << "'s property! Pay up!\n";
			int rentAmount;
			if(isColorSet && numHouses == 0) rentAmount = rent[0]*2;
			else rentAmount = rent[0]*2;

			std::cout << "-" << rentAmount << " <> " << player->name << "\n";
			std::cout << "+" << rentAmount << " <> " << owner->name << "\n";
			player->giveMoneyTo(rentAmount, *owner);
		}
	}
	return;
}

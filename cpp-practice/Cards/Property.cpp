#include "Property.h"
#include "../Player.h"
#include <iostream>
#include <print>
#include <string>

#include "../Board.h"
#include "../Game.h"
#include "RentableCard.h"

Property::Property(
	std::string name,
	int price,
	int colorSetId,
	int pricePerHouse,
	std::array<int, MAX_HOUSES+1> rent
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

int Property::getPricePerHouse(){
	return pricePerHouse;
}

// underscore because unused
int Property::getRentAmount(Game&){
	int rentAmount;
	if(isColorSet && numHouses == 0) rentAmount = rent[0]*2;
	else rentAmount = rent[numHouses];

	return rentAmount;
}

void Property::display(){
	char pState = ' ';
	char mState = ' ';
	char r0 = ' ';
	char r1 = ' ';
	int numHouses = getNumHouses();
	bool isColorSet = checkIsColorSet();
	if(whoOwnsMe() == nullptr) pState = '*';
	if(getMortgageStatus()) mState = '*';

	if(numHouses == 0 && isColorSet) r1 = '*';
	else if(numHouses == 0 && whoOwnsMe() != nullptr) r0 = '*';

	std::print("\n {:.18} \n", "--------------------------------------");
	std::print("| {:<15}{} |\n", getName(), getColorSetId());
	std::print("|{:.18}|\n", "=====================================");
	std::print("|Price:{:>11} | {}\n", getPrice(), pState);
	std::print("|Mortgage:{:>8} | {}\n", getMortgageValue(), mState);
	std::print("|{:18}|\n", "");
	std::print("|Rent{:6}{:<7} | {}\n", "", "=> " + std::to_string(rent[0]), r0);
	std::print("|w/set{:5}{:<7} | {}\n", "", "=> " + std::to_string(rent[0]*2), r1);
	for(int i = 1; i < rent.size(); i++){
		char isActive = ' ';
		if(numHouses == i) isActive = '*';
		std::print("|{} House{:3}{:<7} | {}\n", i, "", "=> " + std::to_string(rent[i]), isActive);
	}
	std::print("{:.20}\n", "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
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

	std::cout << "You landed on " << name << ".\n";
	display();

	if(!owner){
		bool selected = false;
		std::string choice;
		do {
			std::cout << "Would you like to (P)urchase or (A)uction "<< name << ": ";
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

			player->giveMoneyTo(getRentAmount(*game), *owner);
		}
	}
	return;
}

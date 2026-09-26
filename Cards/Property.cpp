#include "Property.h"
#include "../Player.h"
#include <iostream>
#include <string>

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
			}
			else if(choice == "A" || choice == "a"){
				selected = true;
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
		else {
			// CHECK COLOR SET
			// IF COLOR SET THEN CHARGE 2x PRICE
			// OR PRICE WITH HOWEVER MANY HOUSES ON PROP
			// IF NO COLOR SET CHARGE PRICE
		}
	}
	return;
}

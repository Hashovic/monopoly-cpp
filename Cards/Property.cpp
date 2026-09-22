#include "Property.h"
#include "../Player.h"

Property::Property(
	std::string name,
	int boardLocation,
	int colorSetId,
	int price,
	int pricePerHouse,
	int mortgageValue,
	std::array<int, MAX_HOUSES> rent
):
	Card(name, boardLocation),
	colorSetId(colorSetId),
	price(price),
	pricePerHouse(pricePerHouse),
	mortgageValue(mortgageValue),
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

void Property::mortgage(){
	if(!isMortgaged){
		owner->addMoney(mortgageValue);
		isMortgaged = true;
	}
}

void Property::unmortgage(){
	if(isMortgaged){
		owner->removeMoney(1.1*mortgageValue);
		isMortgaged = false;
	}
}

void Property::changeOwnershipTo(Player *player){
	owner = player;
}

Player* Property::whoOwnsMe(){
	return owner;
}

void Property::resolve(Player *player){
	return;
}

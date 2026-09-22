#include "Property.h"
#include "../Player.h"

Property::Property(
	std::string name,
	int colorSetId,
	int price,
	int mortgageValue,
	int pricePerHouse,
	std::array<int, MAX_HOUSES> rent
):
	Card(name),
	colorSetId(colorSetId),
	price(price),
	mortgageValue(mortgageValue),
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

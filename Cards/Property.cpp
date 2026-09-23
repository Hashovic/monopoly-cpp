#include "Property.h"
#include "../Player.h"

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

void Property::resolve(Player *player){
	return;
}

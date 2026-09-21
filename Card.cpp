#include "Card.h"
#include "Player.h"

Card::Card(std::string name, int boardLocation, int colorSetId, int price, int pricePerHouse, int mortgage, std::array<int, 5> rent):
	name(name), boardLocation(boardLocation), colorSetId(colorSetId), price(price), pricePerHouse(pricePerHouse), mortgage(mortgage), rent(rent)
{}

void Card::addHouse(){
	if(numHouses < MAX_HOUSES){
		owner->removeMoney(pricePerHouse);
		numHouses += 1;
	}
}

void Card::removeHouse(){
	if(numHouses > 0){
		owner->addMoney(pricePerHouse/2);
		numHouses -= 1;
	}
}

void Card::mortgage(){
	if(!isMortgaged){
		owner->addMoney(mortgageValue);
		isMortgaged = true;
	}
}

void Card::unmortgage(){
	if(isMortgaged){
		owner->removeMoney(1.1*mortgageValue);
		isMortgaged = false;
	}
}

void Card::changeOwnershipTo(Player *player){
	owner = player;
}

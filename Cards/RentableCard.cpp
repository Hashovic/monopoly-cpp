#include "RentableCard.h"
#include "../Player.h"

RentableCard::RentableCard(std::string name, int price)
	:Card(name), price(price) {}

int RentableCard::getPrice(){
	return price;
}

Player* RentableCard::whoOwnsMe(){
	return owner;
}

void RentableCard::changeOwnershipTo(Player *player){
	owner = player;
}

void RentableCard::mortgage(){
	if(!isMortgaged){
		owner->addMoney(getMortgageValue());
		isMortgaged = true;
	}
}

void RentableCard::unmortgage(){
	if(isMortgaged){
		owner->removeMoney(getUnmortgageValue());
		isMortgaged = false;
	}
}

int RentableCard::getMortgageValue(){
	return price/2;
}

int RentableCard::getUnmortgageValue(){
	return 1.1*price/2;
}

bool RentableCard::getMortgageStatus(){
	return isMortgaged;
}

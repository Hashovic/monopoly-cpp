#include "RentableCard.h"
#include "../../Player.h"

RentableCard::RentableCard(std::string name, int price):
	Card(name), price(price)
{}

int RentableCard::getPrice(){
	return price;
}

Player* RentableCard::whoOwnsMe(){
	return owner;
}

void RentableCard::changeOwnershipTo(Player* player, Board&){
	owner = player;

}

void RentableCard::mortgage(){
	if(owner && !isMortgaged){
		owner->addMoney(getMortgageValue());
		isMortgaged = true;
	}
}

void RentableCard::unmortgage(){
	if(owner && isMortgaged){
		owner->removeMoney(getUnmortgageValue());
		isMortgaged = false;
	}
}

bool RentableCard::getMortgageStatus(){
	return isMortgaged;
}

int RentableCard::getMortgageValue(){
	return price/2;
}
int RentableCard::getUnmortgageValue(){
	return 1.1*price/2;
}

void RentableCard::purchase(Player* player, Board& board){
	if(!owner){
		player->removeMoney(getPrice());
		changeOwnershipTo(player, board);
	}
}

void RentableCard::purchase(Player* player, Board& board, int bidAmount){
	if(!owner){
		player->removeMoney(bidAmount);
		changeOwnershipTo(player, board);
	}
}

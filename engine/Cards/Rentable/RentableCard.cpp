#include "RentableCard.h"
#include "../../Player.h"
#include <format>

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

ActionResult RentableCard::purchase(Player* player, Board& board){
	return purchase(player, board, getPrice());
}

ActionResult RentableCard::purchase(Player* player, Board& board, int purchaseAmount){
	if(!owner){
		if(player->getBalance() < purchaseAmount) return {false, "does not have required funds"};
		player->removeMoney(purchaseAmount);
		changeOwnershipTo(player, board);
		return {std::format("purchased {} for ${}", getName(), purchaseAmount)};
	}
	return {false, "INVALID ACTION"};
}

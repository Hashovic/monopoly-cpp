#include "RentableCard.h"

RentableCard::RentableCard(std::string name, int price):
	Card(name), price(price)
{}

int RentableCard::getPrice(){
	return price;
}

Player* RentableCard::whoOwnsMe(){
	return owner;
}

void RentableCard::changeOwnershipTo(Player* player){
	owner = player;
}

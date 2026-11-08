#include "Player.h"
#include "Board.h"
#include "ActionResult.h"
#include "Cards/Rentable/RentableCard.h"
#include "Constants.h"
#include "Game.h"
#include <format>
#include <iostream>
#include <vector>

Player::Player(std::string name, int bal, int loc):
name(name), balance(bal), location(loc)
{}

int Player::getLocation(){
	return location;
}

std::string Player::getName(){
	return name;
}

int Player::getBalance(){
	return balance;
}

int Player::getNet(Board& board){
	int net = balance;
	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<RentableCard*> cards = board.getPersonal(this);

	for(Property* prop: props) {
		net += prop->getNumHouses() * prop->getPricePerHouse();
	}
	for(RentableCard* card: cards){
		if(card->getMortgageStatus()) net += card->getMortgageValue();
		else net += card->getPrice();
	}

	net += getGOJF() * JAIL_LEAVE_FEE;
	std::cout << net << "\n";

	return net;
}

int Player::getLiquid(Board& board){
	int liquid = balance;

	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<RentableCard*> cards = board.getPersonal(this);

	// amount from selling houses
	for(Property* prop: props) liquid += prop->getNumHouses() * prop->getPricePerHouse() / 2;

	// if not mortgaged, get mortgage value
	for(RentableCard* card: cards) if(!card->getMortgageStatus()) liquid += card->getMortgageValue();
	
	return liquid;
}

bool Player::checkIfBankrupt(Board& board){
	int liquid = getLiquid(board);

	if(liquid < 0){
		return true;
	}
	return false;
}

void Player::moveTo(int space){
	location = space;
}

void Player::goToJail(Board& board){
	moveTo(JAIL_VISITING);
	inJail = true;
}

bool Player::isInJail(){
	return inJail;
}

void Player::leaveJail(){
	roundsInJail = 0;
	inJail = false;
}

int Player::getRoundsInJail(){
	return roundsInJail;
}

void Player::incRoundsInJail(){
	roundsInJail += 1;
}

void Player::addMoney(int amount){
	balance += amount;
}

void Player::removeMoney(int amount){
	balance -= amount;
}

ActionResult Player::buildHouse(Property* prop, Board& board){
	std::vector<Property*> buildable = board.getPersonalBuildable(this);

	for(Property* choice: buildable){
		if(choice == prop) {
			prop->addHouse();
			return {
				std::format("built house on {}", prop->getName())
			};
		}
	}

	return {false, "INVALID"};
}

ActionResult Player::sellHouse(Property* prop, Board& board){
	std::vector<Property*> sellable = board.getPersonalSellable(this);

	for(Property* choice: sellable){
		if(choice == prop) {
			prop->sellHouse();
			return {
				std::format("sold house on {}", prop->getName())
			};
		}
	}
	return {false, "INVALID"};
}

ActionResult Player::mortgage(RentableCard* card, Board& board){
	std::vector<RentableCard*> mortgageable = board.getPersonalMortgageable(this);

	for(RentableCard* choice: mortgageable){
		if(choice == card){
			card->mortgage();
			return {
				std::format("mortgaged {}", card->getName())
			};
		}
	}

	return {false, "INVALID"};
}

ActionResult Player::unmortgage(RentableCard* card, Board& board){
	std::vector<RentableCard*> unmortgageable = board.getPersonalUnmortgageable(this);

	for(RentableCard* choice: unmortgageable){
		if(choice == card){
			card->unmortgage();
			return {
				std::format("unmortgaged {}", card->getName())
			};
		}
	}
	return {false, "INVALID"};
}

void Player::acceptTrade(TradeOffer offer, Board& board) {
	Player& proposer = *offer.proposer;
	bool valid = true;

	if(
		(offer.cash < 0 && -proposer.getBalance() > offer.cash) ||
		(offer.cash > 0 && balance < offer.cash) ||
		(offer.gojf < 0 && -proposer.getGOJF() > offer.gojf) ||
		(offer.gojf > 0 && numGOJF < offer.gojf)
	) valid = false;

	if(valid){
		transferCards(offer.receive, &proposer, board);
		proposer.transferCards(offer.give, this, board);

		if(offer.cash < 0) proposer.giveMoneyTo(-offer.cash, *this);
		else if(offer.cash > 0) giveMoneyTo(offer.cash, proposer);

		if(offer.gojf < 0) proposer.transferGOJF(-offer.gojf, *this);
		else if(offer.gojf > 0) transferGOJF(offer.gojf, proposer);
	}
}

void Player::transferCards(std::vector<RentableCard*> cards, Player *otherPlayer, Board& board){
	for(RentableCard* card: cards) {
		card->changeOwnershipTo(otherPlayer, board);
	}
}

ActionResult Player::giveMoneyTo(int amount, Player &otherPlayer){
	removeMoney(amount);
	otherPlayer.addMoney(amount);
	// return ActionResult(std::format("{1} <> -{0}\n{2} <> +{0}", amount, getName(), otherPlayer.getName()));
	return ActionResult(std::format("paid ${} in rent to {}", amount, otherPlayer.getName()));
}

bool Player::isBankrupt(){
	return bankrupt;
}

void Player::makeBankrupt(){
	bankrupt = true;
}

void Player::incGOJF(){
	numGOJF+=1;
}

void Player::decGOJF(){
	numGOJF-=1;
}

int Player::getGOJF(){
	return numGOJF;
}

void Player::transferGOJF(int amount, Player& otherPlayer) {
	for(int i = 0; i < amount; i++){
		decGOJF();
		otherPlayer.incGOJF();
	}
}

void Player::setCommunityMulti(){
	communityMulti = 2;
}

void Player::resetCommunityMulti(){
	communityMulti = 1;
}

int Player::getCommunityMulti(){
	return communityMulti;
}


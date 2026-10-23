#include "Player.h"
#include "Board.h"
#include "Cards/Rentable/RentableCard.h"
#include "Constants.h"
#include "Game.h"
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

void Player::buildHouse(Property* prop, Board& board){
	std::vector<Property*> buildable = board.getPersonalBuildable(this);

	for(Property* choice: buildable){
		if(choice == prop) {
			prop->addHouse();
			break;
		}
	}
}

void Player::sellHouse(Property* prop, Board& board){
	std::vector<Property*> sellable = board.getPersonalSellable(this);

	for(Property* choice: sellable){
		if(choice == prop) {
			prop->sellHouse();
			break;
		}
	}
}

void Player::mortgage(RentableCard* card, Board& board){
	std::vector<RentableCard*> mortgageable = board.getPersonalMortgageable(this);

	for(RentableCard* choice: mortgageable){
		if(choice == card){
			card->mortgage();
			break;
		}
	}
}

void Player::unmortgage(RentableCard* card, Board& board){
	std::vector<RentableCard*> unmortgageable = board.getPersonalUnmortgageable(this);

	for(RentableCard* choice: unmortgageable){
		if(choice == card){
			card->unmortgage();
			break;
		}
	}
}


void Player::purchase(RentableCard* card, Board& board){
	card->purchase(this, board);
}

void Player::acceptTrade(Player& proposer, TradeOffer offer, Board& board) {
	std::vector<RentableCard*> proposerTrades;
	std::vector<RentableCard*> myTrades;
	bool valid = true;

	for(int proposedId: offer.give){
		RentableCard* card = dynamic_cast<RentableCard*>(board.cards[proposedId].get());
		if(card != nullptr && card->whoOwnsMe() == &proposer) proposerTrades.push_back(card);
		else valid = false;
	}

	for(int giveAwayId: offer.receive){
		RentableCard* card = dynamic_cast<RentableCard*>(board.cards[giveAwayId].get());
		if(card != nullptr && card->whoOwnsMe() == &proposer) myTrades.push_back(card);
		else valid = false;
	}

	if(
		(offer.cash < 0 && proposer.getBalance() < -offer.cash) ||
		(offer.cash > 0 && balance > offer.cash) ||
		(offer.gojf < 0 && proposer.getGOJF() < -offer.gojf) ||
		(offer.gojf > 0 && numGOJF > offer.gojf)
	) valid = false;

	if(valid){
		transferCards(myTrades, &proposer, board);
		proposer.transferCards(proposerTrades, this, board);

		if(offer.cash < 0) proposer.giveMoneyTo(-offer.cash, *this);
		else if(offer.cash > 0) giveMoneyTo(offer.cash, proposer);

		if(offer.gojf < 0) proposer.transferGOJF(-offer.gojf, *this);
		else if(offer.cash > 0) transferGOJF(offer.gojf, proposer);
	}
}

void Player::transferCards(std::vector<RentableCard*> cards, Player *otherPlayer, Board& board){
	for(RentableCard* card: cards) {
		card->changeOwnershipTo(otherPlayer, board);
	}
}

void Player::giveMoneyTo(int amount, Player &otherPlayer){
	removeMoney(amount);
	otherPlayer.addMoney(amount);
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


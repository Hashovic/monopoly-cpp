#include "Player.h"

Player::Player(std::string name, int bal, int loc): name(name), balance(bal), location(loc) {}

void Player::moveTo(int space){
	location = space;
}

int Player::getLocation(){
	return location;
}

void Player::transferCard(std::vector<Property*> cards, Player *otherPlayer){
	return;
}

void Player::giveMoneyTo(int amount, Player &otherPlayer){
	this->removeMoney(amount);
	otherPlayer.addMoney(amount);
}

int Player::getNet(){
	return 0;
}

bool Player::isBankrupt(){
	return bankrupt;
}

void Player::makeBankrupt(){
	bankrupt = true;
}

void Player::goToJail(){
	inJail = true;
}

void Player::leaveJail(){
	inJail = false;
}

bool Player::isInJail(){
	return inJail;
}

int Player::getBalance(){
	return balance;
}

void Player::addMoney(int amount){
	balance += amount;
}

void Player::removeMoney(int amount){
	balance -= amount;
}

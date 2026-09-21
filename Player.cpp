#include "Player.h"

Player::Player(int bal, int loc): balance(bal), location(loc) {}

void Player::move(int spaces){
	location += spaces;
	location %= 36;
}

int Player::getLocation(){
	return location;
}

void Player::transferCard(std::vector<Property*> cards, Player *otherPlayer){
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

int Player::getBalance(){
	return balance;
}

void Player::addMoney(int amount){
	balance += amount;
}

void Player::removeMoney(int amount){
	balance -= amount;
}

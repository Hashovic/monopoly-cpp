#include "Player.h"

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

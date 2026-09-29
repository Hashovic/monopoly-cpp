#include "Player.h"
#include <iostream>
#include <string>
#include <vector>
#include "Cards/Property.h"
#include "Cards/Railroad.h"
#include "Cards/Utility.h"
#include "Constants.h"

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

void Player::buildHouse(Board& board){
	bool completed = false;

	std::cout << "\n";
	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<Property*> buildable;

	for(Property* prop: props){
		if(prop->checkIsColorSet() && prop->getNumHouses() < MAX_HOUSES){
			buildable.push_back(prop);
		}
	}

	if(buildable.empty()){
		std::cout << "You don't have any buildable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nChoices: \n";
		for(int i = 0; i < buildable.size(); i++){
			std::cout <<  "( " <<  i  << " ) -> "<< buildable[i]->getName() << " = " << buildable[i]->getNumHouses() << "\n";
		}

		do {
			std::cout << "\n> ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice >= buildable.size());

		buildable[choice]->addHouse();
		std::cin.ignore(10000, '\n');
	}
}

void Player::sellHouse(Board& board){
	bool completed = false;

	std::cout << "\n";
	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<Property*> sellable;

	for(Property* prop: props){
		if(prop->getNumHouses() > 0){
			sellable.push_back(prop);
		}
	}

	if(sellable.empty()){
		std::cout << "You don't have any sellable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nChoices: \n";
		for(int i = 0; i < sellable.size(); i++){
			std::cout <<  "( " <<  i  << " ) -> "<< sellable[i]->getName() << " = " << sellable[i]->getNumHouses() << "\n";
		}

		do {
			std::cout << "\n> ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice >= sellable.size());

		sellable[choice]->sellHouse();
		std::cin.ignore(10000, '\n');
	}
}

void Player::displayAssets(Board& board){
	std::cout << "Name: " << name << "\n";
	std::cout << "Balance: " << balance << "\n";
	std::cout << "Location: " << location << "\n";

	std::vector<Property*> personalProps = board.getPersonalProps(this);
	std::vector<Railroad*> personalRails = board.getPersonalRails(this);
	std::vector<Utility*> personalUtils = board.getPersonalUtils(this);

	// PROPERTIES
	if(personalProps.empty()) std::cout << "No Properties Owned\n";
	else std::cout << "Property Info:\n\n";
	for(Property* prop: personalProps){
		bool mortgaged = prop->getMortgageStatus();
		bool fullSet = prop->checkIsColorSet();

		std::cout << "Name: " << prop->getName() << "\n";
		std::cout << "Color Set Id: " << prop->getColorSetId() << "\n\n";

		if(mortgaged) std::cout << "Mortgaged? Yes\n";
		else {
			std::cout << "Mortgaged? No\n";

			if(fullSet) std::cout << "Full Set? Yes\n";
			else std::cout << "Full Set? No\n";
		}

		std::cout << "\n";
	}

	// RAILROADS
	if(personalRails.empty()) std::cout << "No Railroads Owned\n";
	else {
		int railsLen = personalRails.size();
		std::cout << "Railroad Info:\n\n";
		std::cout << "Num Railroads: " << railsLen << "\n";
		std::cout << "Rent Received: " << personalRails[0]->rent[railsLen-1] << "\n";
		std::cout << "Railroads Owned:\n";
	}
	for(Railroad* rail: personalRails){
		std::cout << rail->getName() << "\n";
	}

	// UTILITIES
	if(personalUtils.empty()) std::cout << "No Utilities Owned\n";
	else {
		int utilsLen = personalUtils.size();
		std::cout << "Utility Info:\n\n";
		std::cout << "Num Utils: " << utilsLen << "\n";
		std::cout << "Rent Received: Roll x " << personalUtils[0]->multiplier[utilsLen-1] << "\n";
		std::cout << "Utils Owned:\n";
	}
	for(Utility* util: personalUtils){
		std::cout << util->getName() << "\n";
	}
	std::cout << std::endl;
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

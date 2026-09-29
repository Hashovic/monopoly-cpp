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
		int propNumHouses = prop->getNumHouses();

		// Does it have a colorset or max number of houses?
		if(prop->checkIsColorSet() && propNumHouses < MAX_HOUSES){
			std::vector<Property*>& colorCombo = board.getColorSetCombo(prop->getColorSetId());
			int leastNumHouses = colorCombo[0]->getNumHouses();

			// Does any card in the colorset have more houses than it
			// if not, then add it to buildable
			for(Property* colorProp: colorCombo){
				int numHouses = colorProp->getNumHouses();
				if(numHouses < leastNumHouses) leastNumHouses = numHouses;
			}

			if(propNumHouses <= leastNumHouses) buildable.push_back(prop);
		}
	}

	if(buildable.empty()){
		std::cout << "You don't have any buildable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nBuild Choices: \n";
		std::cout <<  "( 0 ) -> Exit\n";
		for(int i = 0; i < buildable.size(); i++){
			std::cout <<  "( " <<  i+1  << " ) -> "<< buildable[i]->getName() << " = " << buildable[i]->getNumHouses() << " houses\n";
		}

		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > buildable.size());

		if(choice != 0) buildable[choice-1]->addHouse();
		std::cin.ignore(10000, '\n');
	}
}

void Player::sellHouse(Board& board){
	bool completed = false;

	std::cout << "\n";
	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<Property*> sellable;

	for(Property* prop: props){
		int propNumHouses = prop->getNumHouses();

		// Are there any houses on the property
		if(propNumHouses > 0){
			std::vector<Property*>& colorCombo = board.getColorSetCombo(prop->getColorSetId());
			int maxNumHouses = colorCombo[0]->getNumHouses();

			// Does any card in the colorset have less houses than it
			// if not, then add it to sellable
			for(Property* colorProp: colorCombo){
				int numHouses = colorProp->getNumHouses();
				if(numHouses > maxNumHouses) maxNumHouses = numHouses;
			}

			if(propNumHouses >= maxNumHouses) sellable.push_back(prop);
		}
	}

	if(sellable.empty()){
		std::cout << "You don't have any sellable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "Len: "<< sellable.size() <<"\n";
		std::cout << "\nSell Choices: \n";
		std::cout <<  "( 0 ) -> Exit\n";
		for(int i = 0; i < sellable.size(); i++){
			std::cout <<  "( " <<  i+1  << " ) -> "<< sellable[i]->getName() << " = " << sellable[i]->getNumHouses() << "\n";
		}

		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > sellable.size());

		if(choice != 0) sellable[choice-1]->sellHouse();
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

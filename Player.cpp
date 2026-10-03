#include "Player.h"
#include <iostream>
#include <print>
#include <string>
#include <map>
#include <vector>
#include "Cards/Property.h"
#include "Cards/Railroad.h"
#include "Cards/Utility.h"
#include "Cards/RentableCard.h"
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
	removeMoney(amount);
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
			bool hasMortgagedProp = false;

			// Does any card in the colorset have more houses than it
			// if not, then add it to buildable
			for(Property* colorProp: colorCombo){
				int numHouses = colorProp->getNumHouses();
				if(numHouses < leastNumHouses) leastNumHouses = numHouses;
				if(colorProp->getMortgageStatus()) hasMortgagedProp = true;
			}

			if(propNumHouses <= leastNumHouses && !hasMortgagedProp) buildable.push_back(prop);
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
			std::cout <<  "( " <<  i+1 << " ) -> "
				<< buildable[i]->getName()
				<< " = " << buildable[i]->getNumHouses() << " houses "
				<< "(-" << buildable[i]->getPricePerHouse() << ")\n";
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
			std::cout <<  "( " <<  i+1  << " ) -> "
				<< sellable[i]->getName()
				<< " = " << sellable[i]->getNumHouses() << " houses"
				<< "(+" << sellable[i]->getPricePerHouse() / 2 << ")\n";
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


void Player::mortgage(Board& board){
	bool completed = false;

	std::cout << "\n";
	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<Railroad*> rails = board.getPersonalRails(this);
	std::vector<Utility*> utils = board.getPersonalUtils(this);

	std::vector<RentableCard*> mortgageable;

	// For all properties, check if:
	// 1 -> is it mortgaged already?
	// 2 -> does it or any props in colorSet have houses?
	// = if "no" to questions above then add to mortgageable
	for(Property* prop: props){
		// not mortgaged?
		if(!prop->getMortgageStatus()){
			std::vector<Property*>& colorCombo = board.getColorSetCombo(prop->getColorSetId());
			bool setHasHouse = false;
			for(Property* colorProp: colorCombo){
				// prop in set has a house?
				if(colorProp->getNumHouses() > 0) setHasHouse = true;
			}

			if(!setHasHouse) mortgageable.push_back(prop);
		}
	}

	// Add railroads to mortgageable
	for(Railroad* rail: rails){
		if(!rail->getMortgageStatus()) mortgageable.push_back(rail);
	}

	// Add utilities to mortgageable
	for(Utility* util: utils) {
		if(!util->getMortgageStatus()) mortgageable.push_back(util);
	}

	if(mortgageable.empty()){
		std::cout << "You don't have any properties you can mortgage...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nMortgage Choices: \n";
		std::cout <<  "( 0 ) -> Exit\n";
		for(int i = 0; i < mortgageable.size(); i++){
			std::cout <<  "( " <<  i+1  << " ) -> "<< mortgageable[i]->getName() << "\n";
		}

		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > mortgageable.size());

		if(choice != 0) mortgageable[choice-1]->mortgage();
		std::cin.ignore(10000, '\n');
	}
}

void Player::unmortgage(Board& board){
	bool completed = false;

	std::cout << "\n";
	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<Railroad*> rails = board.getPersonalRails(this);
	std::vector<Utility*> utils = board.getPersonalUtils(this);

	std::vector<RentableCard*> unmortgageable;

	// For all properties, check if it is mortgaged, if it is then add it
	for(Property* prop: props){
		if(prop->getMortgageStatus()) unmortgageable.push_back(prop);
	}

	// Add railroads to unmortgageable
	for(Railroad* rail: rails){
		if(rail->getMortgageStatus()) unmortgageable.push_back(rail);
	}

	// Add utilities to unmortgageable
	for(Utility* util: utils) {
		if(util->getMortgageStatus()) unmortgageable.push_back(util);
	}

	if(unmortgageable.empty()){
		std::cout << "You don't have any properties you can mortgage...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nMortgage Choices: \n";
		std::cout <<  "( 0 ) -> Exit\n";
		for(int i = 0; i < unmortgageable.size(); i++){
			std::cout <<  "( " <<  i+1  << " ) -> "<< unmortgageable[i]->getName() << "\n";
		}

		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > unmortgageable.size());

		if(choice != 0) unmortgageable[choice-1]->unmortgage();
		std::cin.ignore(10000, '\n');
	}
}

void Player::displayAssets(Board& board){
	std::cout << "Name: " << name << "\n";
	std::cout << "Balance: " << balance << "\n";
	std::cout << "Location: " << board.cards[location]->getName() << "\n";
	if(inJail) std::cout << "IN JAIL\n";

	std::vector<Property*> personalProps = board.getPersonalProps(this);
	std::vector<Railroad*> personalRails = board.getPersonalRails(this);
	std::vector<Utility*> personalUtils = board.getPersonalUtils(this);


	// PROPERTIES
	if(personalProps.empty()) std::cout << "No Properties Owned\n";
	else std::cout << "Property Info:\n* = full set\n";

	std::map<int, std::vector<Property*>> colorMap;

	for(Property* prop: personalProps){
		colorMap[prop->getColorSetId()].push_back(prop);
	}

	for(auto set: colorMap){
		std::cout << "Color Set " << set.first << ":";

		int numCardsInSet = set.second.size();

		if(set.second[0]->checkIsColorSet()) std::cout << " *\n";
		else std::cout << "\n ";

		for(int i = 0; i < numCardsInSet; i++){
			std::print("{:.17}\n","_______________________________");
		}

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("{:16}|\n", set.second[i]->getName());
		}

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("{:.16}|\n","===============================");
		}

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("Price:{:>9} |\n", set.second[i]->getName());
		}

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::string mort = "No";
			if(set.second[i]->getMortgageStatus()) mort = "Yes";
			std::print("Mort:{:>10} |\n", mort);
		}

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("Rent:{:>10} |\n", "");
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
	roundsInJail = 0;
	inJail = false;
}

bool Player::isInJail(){
	return inJail;
}

int Player::getRoundsInJail(){
	return roundsInJail;
}

void Player::incRoundsInJail(){
	roundsInJail++;
}

int Player::getBalance(){
	return balance;
}

void Player::addMoney(int amount){
	std::cout << "+" << amount << " <> " << name << "\n";
	balance += amount;
}

void Player::removeMoney(int amount){
	std::cout << "-" << amount << " <> " << name << "\n";
	balance -= amount;
}

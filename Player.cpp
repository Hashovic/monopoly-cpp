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
#include "Game.h"

Player::Player(std::string name, int bal, int loc): name(name), balance(bal), location(loc) {}

void Player::moveTo(int space){
	location = space;
}

int Player::getLocation(){
	return location;
}

bool Player::checkIfBankrupt(Board& board){
	int money = balance;

	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<RentableCard*> cards = board.getPersonal(this);

	for(Property* prop: props){
		money += prop->getNumHouses() * prop->getPricePerHouse() / 2;
	}

	for(RentableCard* card: cards){
		money += card->getMortgageValue();
	}

	if(money < 0) balance = money;

	return money < 0;
}

void Player::transferCards(std::vector<RentableCard*> cards, Player *otherPlayer){
	for(RentableCard* card: cards) {
		card->changeOwnershipTo(otherPlayer);
	}
}

void Player::trade(Game& game){
	Board& board = game.getBoard();
	std::vector<Player*> players;

	for(int i = 0; i < game.players.size(); i++){
		Player* player = &game.players[i];
		if(player != this){
			players.push_back(player);
		}
	}

	Player* tradeWith;

	std::cout << "Who would you like to trade with?\n";

	std::cout << "(0) -> cancel\n";
	for(int i = 0; i < players.size(); i++){
		std::cout << "(" << i+1 << ") -> " << players[i]->name << "\n";
	}

	int choice = -1;
	do {
		std::cout << "\nChoose Number > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > players.size());

	std::cout << "\n";

	if(choice != 0) tradeWith = players[choice-1];
	else {
		std::cout << "Trade Cancelled\n";
		std::cin.ignore(10000, '\n');
		return;
	}

	std::cin.ignore(10000, '\n');

	std::vector<RentableCard*> personalProps = board.getPersonalTradeable(this);
	std::vector<RentableCard*> personalTrades;

	bool done = false;

	while(!done){
		std::cout << "What would you like to offer?\n";
		std::cout << "Current Selection: ";
		if(personalTrades.empty()) std::cout << "(NONE)";

		for(int i = 0; i < personalTrades.size(); i++){
			std:: cout << personalTrades[i]->getName() << " ";
		}

		std::cout << "\n";

		std::cout << "(-1) -> reset\n";
		std::cout << "(0) -> done\n";
		for(int i = 0; i < personalProps.size(); i++){
			std::cout << "(" << i+1 << ") -> " << personalProps[i]->getName() << "\n";
		}

		choice = -2;
		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -2;
			}

		} while (choice < -1 || (choice != -1 && choice > personalProps.size()));

		std::cout << "\n";

		if(choice == -1){
			for(RentableCard* c: personalTrades){
				personalProps.push_back(c);
			}
			personalTrades.clear();
		}
		else if(choice != 0){
			personalTrades.push_back(personalProps[choice-1]);
			personalProps.erase(personalProps.begin() + choice - 1);
		}
		else {
			done = true;
		}

		std::cin.ignore(10000, '\n');
	}

	int numGOJFoffered = 0;
	done = false;
	while(!done){
		if(numGetOutOfJailFree > 0){
			std::cout << "How many Get Out of Jail Free Cards would you like to offer? (you own: "<< numGetOutOfJailFree <<"):\n";
			std::cout << "Amount > ";
			choice = -1;
			do {
				std::cout << "\nChoose Number > ";

				if(!(std::cin >> choice)){
					std::cin.clear();
					std::cin.ignore(10000, '\n');
					choice = -1;
				}

			} while (choice < 0 || (choice > numGetOutOfJailFree));

			numGOJFoffered = choice;
			done = true;

			std::cout << "\n";
			std::cin.ignore(10000, '\n');
		}
		else{
			done = true;
		}
	}

	std::vector<RentableCard*> otherProps = board.getPersonalTradeable(tradeWith);
	std::vector<RentableCard*> otherTrades;

	done = false;

	while(!done){
		std::cout << "What would you like to receive?\n";
		std::cout << "Current Selection: ";
		if(otherTrades.empty()) std::cout << "(NONE)";

		for(int i = 0; i < otherTrades.size(); i++){
			std:: cout << otherTrades[i]->getName() << " ";
		}

		std::cout << "\n";

		std::cout << "(-1) -> reset\n";
		std::cout << "(0) -> done\n";
		for(int i = 0; i < otherProps.size(); i++){
			std::cout << "(" << i+1 << ") -> " << otherProps[i]->getName() << "\n";
		}

		choice = -2;
		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -2;
			}


		} while (choice < -1 || choice > otherProps.size());

		std::cout << "\n";

		if(choice == -1){
			for(RentableCard* o: otherTrades){
				otherProps.push_back(o);
			}
			otherTrades.clear();
		}
		else if(choice != 0){
			otherTrades.push_back(otherProps[choice-1]);
			otherProps.erase(otherProps.begin() + choice - 1);
		}
		else {
			done = true;
		}

		std::cin.ignore(10000, '\n');
	}

	int numGOJFreceived = 0;
	done = false;
	while(!done){
		int otherNumGOJF = tradeWith->getGetOutOfJailFree();
		if(otherNumGOJF > 0){
			std::cout << "How many Get Out of Jail Free Cards would you like to receive? (they own: "<< otherNumGOJF <<")\n";
			std::cout << "Amount > ";
			choice = -1;
			do {
				std::cout << "\nChoose Number > ";

				if(!(std::cin >> choice)){
					std::cin.clear();
					std::cin.ignore(10000, '\n');
					choice = -1;
				}

			} while (choice < 0 || (choice > otherNumGOJF));

			numGOJFreceived = choice;
			done = true;

			std::cout << "\n";
			std::cin.ignore(10000, '\n');
		}
		else{
			done = true;
		}
	}

	int cash = MAX_TRADE_AMOUNT;
	int myBalance = getBalance();
	int otherBalance = tradeWith->getBalance();

	std::cout << "Amount of money (negative for giving; positive for receiving):\n";
	std::cout << "You have: " << myBalance << "\n";
	std::cout << tradeWith->name << " has: " << otherBalance << "\n";

	do {
		std::cout << "> ";

		if(!(std::cin >> cash)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
		}
	} while (cash > otherBalance || cash < -1*myBalance);

	std::cout << "\n";

	std::cin.ignore(10000, '\n');

	done = false;
	bool cancelled = false;

	while(!done){
		std::string confirm;
		std::cout << "Confirmation:\n";
		std::cout << "You GIVE:\n";
		for(RentableCard* give: personalTrades){
			std::cout << give->getName() << ", ";
		}
		if(cash < 0) std::cout << "$" << -1*cash << "\n";
		else std::cout << "$0\n";
		if(numGOJFoffered > 0){
			std::cout << numGOJFoffered << " Get Out of Jail Free Cards\n";
		}


		std::cout << "You RECEIVE:\n";
		for(RentableCard* receive: otherTrades){
			std::cout << receive->getName() << ", ";
		}
		if(cash > 0) std::cout << "$" << cash << "\n";
		else std::cout << "$0\n";
		if(numGOJFreceived > 0){
			std::cout << numGOJFreceived << " Get Out of Jail Free Cards\n";
		}

		std::cout << "confirm? (Y/n): ";
		std::getline(std::cin, confirm);

		if(confirm.empty() || confirm == "Y" || confirm == "y"){
			done = true;
		}
		else if(confirm == "N" || confirm == "n"){
			done = true;
			cancelled = true;
		}

		std::cout << "\n";
	}

	done = false;
	bool accepted = false;

	while(!done){
		if(!cancelled){
			std::cout << tradeWith->name << ":\n";
			std::cout << "Do you accept this trade offer from " << name << "?\n";
			std::string confirm;
			std::cout << "You GIVE:\n";
			for(RentableCard* receive: otherTrades){
				std::cout << receive->getName() << ", ";
			}
			if(cash > 0) std::cout << "$" << cash << "\n";
			else std::cout << "$0\n";
			if(numGOJFreceived > 0){
				std::cout << numGOJFreceived << " Get Out of Jail Free Cards\n";
			}


			std::cout << "You RECEIVE:\n";
			for(RentableCard* give: personalTrades){
				std::cout << give->getName() << ", ";
			}
			if(cash < 0) std::cout << "$" << -1*cash << "\n";
			else std::cout << "$0\n";
			if(numGOJFoffered > 0){
				std::cout << numGOJFoffered << " Get Out of Jail Free Cards\n";
			}

			std::cout << "confirm? (Y/n): ";
			std::getline(std::cin, confirm);

			if(confirm.empty() || confirm == "Y" || confirm == "y"){
				accepted = true;
				transferCards(personalTrades, tradeWith);
				tradeWith->transferCards(otherTrades, this);

				if(cash < 0) giveMoneyTo(-1*cash, *tradeWith);
				else if(cash > 0) tradeWith->giveMoneyTo(cash, *this);

				if(numGOJFoffered > 0){
					transferGOJF(numGOJFoffered, *tradeWith);
				}
				else if(numGOJFreceived > 0){
					tradeWith->transferGOJF(numGOJFreceived, *this);
				}

				done = true;
			}
			else if(confirm == "N" || confirm == "n") done = true;

			std::cout << "\n";

		}
		else std::cout << "CANCELLED TRADE!!!\n";
	}

	if(!cancelled){
		if(accepted) std::cout << "OFFER ACCEPTED\n";
		else std::cout << "OFFER REJECTED\n";
	}
}

void Player::giveMoneyTo(int amount, Player &otherPlayer){
	removeMoney(amount);
	otherPlayer.addMoney(amount);
}

void Player::transferGOJF(int amount, Player& otherPlayer){
	for(int i = 0; i < amount; i++){
		decGetOutOfJailFree();
		otherPlayer.incGetOutOfJailFree();
	}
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
		std::cout << "You don't have any properties you can unmortgage...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nUnortgage Choices: \n";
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

void Player::displayAssets(Game& game){
	Board& board = game.getBoard();
	int len = 0;

	std::cout << "Name: " << name << "\n";
	std::cout << "Balance: " << balance << "\n";
	std::cout << "Location: " << board.cards[location]->getName() << "\n";
	if(inJail) std::cout << "IN JAIL\n";

	std::vector<Property*> personalProps = board.getPersonalProps(this);
	std::vector<Railroad*> personalRails = board.getPersonalRails(this);
	std::vector<Utility*> personalUtils = board.getPersonalUtils(this);


	// PROPERTIES
	if(personalProps.empty()) std::cout << "\nNo Properties Owned\n";
	else std::cout << "\nProperty Info:\n(* = full set)\n\n";

	std::map<int, std::vector<Property*>> colorMap;

	for(Property* prop: personalProps){
		colorMap[prop->getColorSetId()].push_back(prop);
	}

	// auto infers the type of the map
	for(auto set: colorMap){
		std::cout << "Color Set " << set.first << ":";

		int numCardsInSet = set.second.size();

		if(set.second[0]->checkIsColorSet()) std::cout << " *\n";
		else std::cout << "\n";

		for(int i = 0; i < numCardsInSet; i++){
			std::print(" {:.16}","_______________________________");
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("{:16}|", set.second[i]->getName());
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("{:.16}|","===============================");
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("Price: {:>8} |", set.second[i]->getPrice());
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::string mort = "No";
			if(set.second[i]->getMortgageStatus()) mort = "Yes";
			std::print("Mort: {:>9} |", mort);
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("Rent: {:>9} |", set.second[i]->getRentAmount(game));
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("#House: {:>7} |", set.second[i]->getNumHouses());
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < numCardsInSet; i++){
			std::print("$/H: {:>10} |", set.second[i]->getPricePerHouse());
		}
		std::cout << "\n";

		for(int i = 0; i < numCardsInSet; i++){
			std::print("{:.17}","^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
		}
		std::cout << "^\n";

		std::cout << "\n";
	}

	// RAILROADS
	if(personalRails.empty()) std::cout << "No Railroads Owned\n";
	else {
		len = personalRails.size();
		std::cout << "\nRailroads: ("<< personalRails.size() << ")\n";
		std::cout << "Rent: " << personalRails[0]->getRentAmount(game) << "\n";
	}

	if(len > 0){
		for(int i = 0; i < len; i++){
			std::print(" {:.16}","_______________________________");
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < len; i++){
			std::print("{:16}|", personalRails[i]->getName());
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < len; i++){
			std::print("{:.16}|","===============================");
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < len; i++){
			std::string mort = "No";
			if(personalRails[i]->getMortgageStatus()) mort = "Yes";
			std::print("Mort: {:>9} |", mort);
		}
		std::cout << "\n";

		for(int i = 0; i < len; i++){
			std::print("{:.17}","^^^^^^^^^^^^^^^^^^^^^^^^^^");
		}
		std::cout << "^\n";
	}
	// UTILITIES
	if(personalUtils.empty()) std::cout << "No Utilities Owned\n";
	else {
		len = personalUtils.size();
		std::cout << "\nUtils: ("<< len << ")\n";
		std::cout << "Rent: x" << personalUtils[0]->getMultiplier(game) << "\n";
	}

	if(len > 0){
		for(int i = 0; i < len; i++){
			std::print(" {:.16}","_______________________________");
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < len; i++){
			std::print("{:16}|", personalUtils[i]->getName());
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < len; i++){
			std::print("{:.16}|","===============================");
		}
		std::cout << "\n";

		std::cout << "|";
		for(int i = 0; i < len; i++){
			std::string mort = "No";
			if(personalUtils[i]->getMortgageStatus()) mort = "Yes";
			std::print("Mort: {:>9} |", mort);
		}
		std::cout << "\n";

		for(int i = 0; i < len; i++){
			std::print("{:.17}","^^^^^^^^^^^^^^^^^^^^^^^^^^");
		}
		std::cout << "^\n";
	}
}

int Player::getNet(Board& board){
	int net = balance;

	std::vector<Property*> props = board.getPersonalProps(this);
	std::vector<Railroad*> rails = board.getPersonalRails(this);
	std::vector<Utility*> utils = board.getPersonalUtils(this);

	for(Property* prop: props) {
		if(prop->getMortgageStatus()) net += prop->getMortgageValue();
		else net += prop->getPrice();

		net += prop->getNumHouses() * prop->getPricePerHouse();
	}

	for(Railroad* rail: rails) {
		if(rail->getMortgageStatus()) net += rail->getMortgageValue();
		else net += rail->getPrice();
	}

	for(Utility* util: utils) {
		if(util->getMortgageStatus()) net += util->getMortgageValue();
		else net += util->getPrice();
	}
	
	for(int i = 0; i < getGetOutOfJailFree(); i++){
		net += JAIL_LEAVE_FEE;
	}

	return net;
}

bool Player::isBankrupt(){
	return bankrupt;
}

void Player::makeBankrupt(){
	bankrupt = true;
}

void Player::goToJail(Board& board){
	moveTo(board.getJailSpace());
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

void Player::incGetOutOfJailFree(){
	numGetOutOfJailFree++;
}

void Player::decGetOutOfJailFree(){
	numGetOutOfJailFree--;
}

int Player::getGetOutOfJailFree(){
	return numGetOutOfJailFree;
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

void Player::addMoney(int amount){
	std::cout << "+" << amount << " <> " << name << "\n";
	balance += amount;
}

void Player::removeMoney(int amount){
	std::cout << "-" << amount << " <> " << name << "\n";
	balance -= amount;
}

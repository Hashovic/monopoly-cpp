#include "HumanCLIController.h"
#include "Game.h"
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <vector>

HumanCLIController::HumanCLIController(Game& game): PlayerController(game) {}

Action HumanCLIController::decide(Player *actor){
	Action chosenAction(actor);
	const std::vector<Action> legalActions = game.getLegalActions(actor);

	TradeContext context = game.getTradeContext(actor);

	std::string choice;
	bool inJail = actor->isInJail();

	bool canBuild = false;
	bool canSell = false;
	bool canMort = false;
	bool canUnmort = false;
	bool canProp = false;
	bool canRoll = false;
	bool canPay = false;
	bool canGOJF = false;
	bool canEnd = false;

	std::string prompt = "\nWhat action would you like to perform?\n";
	prompt += "[B]alance & Assets, [G]ame state";

	if(!context.others.empty()){
		canProp = true;
		prompt += ", [T]rade";
	}

	for(Action a: legalActions){
		switch (a.type){
			// ======== ONE OFF ACTIONS (non-standard prompt) ========
			case ActionType::AcceptTrade:
			case ActionType::RejectTrade: return acceptTrade(actor);

			case ActionType::FixNegBalance: return getOutOfBankruptcy(actor, legalActions);

			case ActionType::BuyProp:
			case ActionType::Auction: return buyProp(actor, legalActions);

			case ActionType::Bid:
			case ActionType::Fold: return auctionTurn(actor, legalActions);

			// ======== STANDARD ACTIONS ========
			case ActionType::BuildHouse:{
				if(!canBuild) prompt += ", buil[D]";
				canBuild = true;
				break;
			}
			case ActionType::SellHouse:{
				if(!canSell) prompt += ", [S]ell";
				canSell = true;
				break;
			}
			case ActionType::Mortgage:{
				if(!canMort) prompt += ", [M]ortgage";
				canMort = true;
				break;
			}
			case ActionType::Unmortgage:{
				if(!canUnmort) prompt += ", [U]nmortgage";
				canUnmort = true;
				break;
			}

			case ActionType::PayJailFine:
				canPay = true;
				break;
			case ActionType::UseGOJF:
				canGOJF = true;
				break;

			case ActionType::RollDice: {
				canRoll = true;
				break;
			}
			case ActionType::EndTurn:
				canEnd = true;
				break;

			default: break;
		}
	}

	if(canRoll){
		if(inJail) {
			prompt += "\nJAIL: ";

			if(canPay) prompt += std::format("\n[P]ay {} & Roll", JAIL_LEAVE_FEE);
			if(canGOJF) prompt += "\nuse goj[F] card";

			prompt += "\nor [Enter] to roll for doubles: ";
		}
		else prompt += ", or [Enter] to roll: ";
	}
	else if(canEnd){
		prompt += ", or [Enter] to end your turn: ";
	}

	std::cout << prompt;
	std::getline(std::cin, choice);

	if(choice.empty()){
		if(canRoll) chosenAction.type = ActionType::RollDice;
		else if(canEnd) chosenAction.type = ActionType::EndTurn;
	}

	else if(choice == "b" || choice == "B") displayAssets(*actor);
	else if(choice == "g" || choice == "G") display();
	else if(canBuild && (choice == "d" || choice == "D")){
		chosenAction = buildHouse(actor, legalActions);
	}
	else if(canSell && (choice == "s" || choice == "S")){
		chosenAction = sellHouse(actor, legalActions);
	}
	else if(canMort && (choice == "m" || choice == "M")){
		chosenAction = mortgage(actor, legalActions);
	}
	else if(canUnmort && (choice == "u" || choice == "U")){
		chosenAction = unmortgage(actor, legalActions);
	}
	else if(canProp && (choice == "t" || choice == "T")){
		chosenAction = proposeTrade(actor, context);
	}
	else if(canPay && (choice == "p" || choice == "P")){
		chosenAction.type = ActionType::PayJailFine;
	}
	else if(canGOJF && (choice == "f" || choice == "F")){
		chosenAction.type = ActionType::UseGOJF;
	}

	return chosenAction;
};

Action HumanCLIController::acceptTrade(Player* player){
	auto offer = game.getActiveTrade();
	bool done = false;
	Action chosenAction(player);
	bool accepted = false;
	if(offer){
		while(!done){
			std::string confirm;
			std::cout << player->getName() << ":\n";
			std::cout << "Do you accept this trade offer from" << offer->proposer->getName() << "?\n";

			std::cout << "You GIVE:\n";
			for(RentableCard* give: offer->receive){
				std::cout << give->getName() << ", ";
			}
			if(offer->cash > 0) std::cout << "$" << offer->cash << "\n";
			else std::cout << "$0\n";

			if(offer->gojf > 0) std::cout << offer->gojf << " GOJF Cards\n";

			std::cout << "You RECEIVE:\n";
			for(RentableCard* receive: offer->give){
				std::cout << receive->getName() << ", ";
			}
			if(offer->cash < 0) std::cout << "$" << -offer->cash << "\n";
			else std::cout << "$0\n";

			if(offer->gojf < 0) std::cout << -offer->gojf << " GOJF Cards\n";

			std::cout << "confirm? (Y/n): ";
			std::getline(std::cin, confirm);

			if(confirm.empty() || confirm == "Y" || confirm == "y"){
				done = true;
				std::cout << "OFFER ACCEPTED\n";
				accepted = true;
			}
			else if(confirm == "N" || confirm == "n"){
				done = true;
				std::cout << "OFFER REJECTED\n";
			}

			std::cout << "\n";
		}
	}

	if(accepted) chosenAction.type = ActionType::AcceptTrade;
	else chosenAction.type = ActionType::RejectTrade;

	return chosenAction;
}

Action HumanCLIController::getOutOfBankruptcy(Player* player, const std::vector<Action> legalActions){
	std::string prompt = "";
	int count = 0;
	int mortNum = -1;
	int sellNum = -1;
	Action chosenAction(player);

	std::cout << "\nYou have a debt!\n";
	prompt = std::format("What would you like to do (balance: {}, liquid: {})\n(0) -> GIVE UP", player->getBalance(), player->getLiquid(game.getBoard()));

	for(Action legal: legalActions){
		switch(legal.type){
			case ActionType::SellHouse:
				prompt += std::format("\n({}) -> Sell House", ++count);
				sellNum = count;
				break;
			case ActionType::Mortgage:
				prompt += std::format("\n({}) -> Mortgage Property", ++count);
				mortNum = count;
				break;
			default:
				break;
		}
	}
	std::cout << prompt;
	int choice = -1;
	do {
		std::cout << "\nChoose > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > count);


	if(choice == 0) chosenAction.type = ActionType::GiveUp;
	else if(choice == mortNum) chosenAction = mortgage(player, legalActions);
	else if(choice == sellNum) chosenAction = sellHouse(player, legalActions);

	std::cin.ignore(10000, '\n');
	std::cout << "\n";
	return chosenAction;
}

Action HumanCLIController::buildHouse(Player* curPlayer, std::vector<Action> legal){
	std::vector<Action> build;
	for(Action a: legal){
		if(a.type == ActionType::BuildHouse){
			build.push_back(a);
		}
	}

	std::cout << "\n";

	if(build.empty()){
		std::cout << "You don't have any buildable properties...\n";
		return {};
	}

	int choice;
	std::cout << "\nBuild Choices: (bal = " << curPlayer->getBalance() << ")";
	std::cout <<  "\n( 0 ) -> Exit";

	for(int i = 0; i < build.size(); i++){
		Property* prop = std::get<Property*>(build[i].target);
		std::print("\n( {} ) -> {} = {} houses (-{})", i+1,
			prop->getName(),
			prop->getNumHouses(),
			prop->getPricePerHouse()
		);
	}

	do {
		std::cout << "\nChoose Number > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > build.size());

	std::cin.ignore(10000, '\n');
	if(choice != 0) return build[choice-1];

	return {};
}

Action HumanCLIController::sellHouse(Player* curPlayer, std::vector<Action> legal){
	std::vector<Action> sell;
	for(Action a: legal){
		if(a.type == ActionType::SellHouse){
			sell.push_back(a);
		}
	}

	std::cout << "\n";

	if(sell.empty()){
		std::cout << "You don't have any sellable properties...\n";
		return {};
	}

	int choice;
	std::cout << "\nSell Choices: (bal = " << curPlayer->getBalance() << ")";
	std::cout <<  "\n( 0 ) -> Exit";

	for(int i = 0; i < sell.size(); i++){
		Property* prop = std::get<Property*>(sell[i].target);
		std::print("\n( {} ) -> {} = {} houses (+{})", i+1,
			prop->getName(),
			prop->getNumHouses(),
			prop->getPricePerHouse()/2
		);
	}

	do {
		std::cout << "\nChoose Number > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > sell.size());

	std::cin.ignore(10000, '\n');
	if(choice != 0) return sell[choice-1];

	return {};
}

Action HumanCLIController::mortgage(Player* curPlayer, std::vector<Action> legal){
	std::vector<Action> mortgage;
	for(Action a: legal){
		if(a.type == ActionType::Mortgage){
			mortgage.push_back(a);
		}
	}

	std::cout << "\n";

	if(mortgage.empty()){
		std::cout << "You don't have any mortgageable properties...\n";
		return {};
	}

	int choice;
	std::cout << "\nMortgage Choices: (bal = " << curPlayer->getBalance() << ")";;
	std::cout <<  "\n( 0 ) -> Exit";

	for(int i = 0; i < mortgage.size(); i++){
		RentableCard* card = std::get<RentableCard*>(mortgage[i].target);
		std::print("\n( {} ) -> {} (+{})",
			i+1,
			card->getName(),
			card->getMortgageValue()
		);
	}

	do {
		std::cout << "\nChoose Number > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > mortgage.size());

	std::cin.ignore(10000, '\n');
	if(choice != 0) return mortgage[choice-1];

	return {};
}

Action HumanCLIController::unmortgage(Player* curPlayer, std::vector<Action> legal){
	std::vector<Action> unmortgage;
	for(Action a: legal){
		if(a.type == ActionType::Unmortgage){
			unmortgage.push_back(a);
		}
	}

	std::cout << "\n";

	if(unmortgage.empty()){
		std::cout << "You don't have any unmortgageable properties...\n";
		return {};
	}

	int choice;
	std::cout << "\nUnmortgage Choices: (bal = " << curPlayer->getBalance() << ")";
	std::cout <<  "\n( 0 ) -> Exit";

	for(int i = 0; i < unmortgage.size(); i++){
		RentableCard* card = std::get<RentableCard*>(unmortgage[i].target);
		std::print("\n( {} ) -> {} (-{})",
			i+1,
			card->getName(),
			card->getUnmortgageValue()
		);
	}

	do {
		std::cout << "\nChoose Number > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > unmortgage.size());

	std::cin.ignore(10000, '\n');
	if(choice != 0) return unmortgage[choice-1];

	return {};
}


Action HumanCLIController::buyProp(Player* player, std::vector<Action> legalActions){
	PropSelection selection;
	Action chosenAction(player);
	RentableCard* landedOn = nullptr;

	for(Action a: legalActions){
		if(a.type == ActionType::BuyProp){
			landedOn = std::get<RentableCard*>(a.target);
			break;
		}
	}

	bool done = false;
	bool accepted = false;

	if(landedOn != nullptr) {
		while(!done){
			std::string confirm;
			selection.card = landedOn;
			std::cout << "\nWould you like to purchase " << landedOn->getName() << "?\n";
			std::cout << "[d/Y/n]: ";
			std::getline(std::cin, confirm);

			if(confirm.empty() || confirm == "Y" || confirm == "y"){
				done = true;
				accepted = true;
			}
			else if(confirm == "N" || confirm == "n"){
				done = true;
			}
			else if(confirm == "D" || confirm == "d"){
				displayCard(landedOn);
			}
			std::cout << "\n";
		}

		chosenAction.target = landedOn;

		if(accepted) chosenAction.type = ActionType::BuyProp;
		else chosenAction.type = ActionType::Auction;
	}

	return chosenAction;
}

Action HumanCLIController::proposeTrade(Player* proposer, TradeContext personal){
	TradeOffer offer;
	TradePossibility tradeWith;

	// ============ CHOOSE WHO TO TRADE WITH ============

	std::cout << "Who would you like to trade with?\n";

	std::cout << "(0) -> cancel\n";
	for(int i = 0; i < personal.others.size(); i++){
		Player* player = personal.others[i].player;
		std::cout << "(" << i+1 << ") -> " << player->getName() << "\n";
	}

	int choice = -1;
	do {
		std::cout << "\nChoose Number > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice < 0 || choice > personal.others.size());

	std::cout << "\n";

	if(choice != 0) tradeWith = personal.others[choice-1];
	else {
		std::cout << "Trade Cancelled\n";
		std::cin.ignore(10000, '\n');
		return {};
	}

	std::cin.ignore(10000, '\n');

	std::vector<RentableCard*> personalProps = personal.giveable;
	std::vector<RentableCard*> personalTrades;

	// ============ CHOOSE WHAT TO OFFER ============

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


	// ============ CHOOSE WHAT TO RECEIVE ============

	std::vector<RentableCard*> otherProps = tradeWith.giveable;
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

	// ============ GOJF Amount ============

	int numGOJF = 0;
	int proposerGOJF = personal.gojfGiveable;
	int otherGOJF = tradeWith.gojfGiveable;
	if(otherGOJF > 0 || proposerGOJF > 0){
		std::cout << "Amount of GOJF cards? (-ve for giving; +ve for receiving)\n"
			<< "(you own: "<< proposerGOJF <<")\n"
			<< "(they own: "<< otherGOJF <<")";
		choice = 0;
		do {
			std::cout << "\n > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				continue;
			}

		} while (choice > otherGOJF || choice < -proposerGOJF);

		numGOJF = choice;

		std::cout << "\n";
		std::cin.ignore(10000, '\n');
	}
	
	// // ============== Cash Amount ============
	
	int cash = 0;
	int myBalance = personal.cashGiveable;
	int otherBalance = tradeWith.cashGiveable;

	std::cout << "Amount of money (negative for giving; positive for receiving):\n";
	std::cout << "You have: " << myBalance << "\n";
	std::cout << tradeWith.player->getName() << " has: " << otherBalance << "\n";

	do {
		std::cout << "\n > ";

		if(!(std::cin >> cash)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			continue;
		}
	} while (cash > otherBalance || cash < -myBalance);

	std::cout << "\n";

	std::cin.ignore(10000, '\n');

	// ======== CONFIRMATION =========

	done = false;
	bool cancelled = false;

	while(!done){
		std::string confirm;
		std::cout << "Confirmation:\n";
		std::cout << "You GIVE:\n";
		for(RentableCard* give: personalTrades){
			std::cout << give->getName() << ", ";
		}
		if(cash < 0) std::cout << "$" << -cash << "\n";
		else std::cout << "$0\n";

		if(numGOJF < 0) std::cout << -numGOJF << " GOJF Cards\n";

		std::cout << "You RECEIVE:\n";
		for(RentableCard* receive: otherTrades){
			std::cout << receive->getName() << ", ";
		}
		if(cash > 0) std::cout << "$" << cash << "\n";
		else std::cout << "$0\n";
		if(numGOJF > 0) std::cout << numGOJF << " GOJF Cards\n";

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

	if(!cancelled){
		std::cout << "\nTrade Proposed!\n";
		offer.cash = cash;
		offer.gojf = numGOJF;
		offer.give = personalTrades;
		offer.receive = otherTrades;
		offer.proposer = proposer;
		offer.recepient = tradeWith.player;
		return { proposer, ActionType::ProposeTrade, offer };
	}

	std::cout << "\nTrade Cancelled.\n";
	return {};
}

Action HumanCLIController::auctionTurn(Player* player, std::vector<Action> legal){
	Auction* auction = game.getActiveAuction();
	if(auction == nullptr) return {};

	Action chosenAction(player);
	bool canMort = false;
	bool canSell = false;

	std::string prompt = "Would you like to [B]id, [F]old";

	for(Action a: legal){
		switch(a.type) {
			case ActionType::Mortgage:
				if(!canMort) prompt += ", [M]ortgage";
				canMort = true;
				break;
			
			case ActionType::SellHouse:
				if(!canSell) prompt += ", [S]ell";
				canSell = true;
				break;

			default: break;
		}
	}

	prompt += "?\n";

	bool willBid = false;
	int choice;

	while(!willBid){
		std::string confirm;
		std::cout << "\n" << player->getName() << ": (bal = " << player->getBalance() << " )\n";
		std::cout << "The bid is currently at: $" << auction->highestBid << "\n";
		std::cout << prompt;

		std::getline(std::cin, confirm);

		if(confirm.empty() || confirm == "B" || confirm == "b"){
			willBid = true;
		}
		else if(confirm == "F" || confirm == "f") return { player, ActionType::Fold };
		else if(canMort && (confirm == "M" || confirm == "m")) return mortgage(player, legal);
		else if(canSell && (confirm == "S" || confirm == "s")) return sellHouse(player, legal);

		std::cout << "\n";
	}

	std::cout << "What would you like to bid? (0 to fold)";

	do {
		std::cout << "\n > ";

		if(!(std::cin >> choice)){
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = -1;
		}

	} while (choice != 0 && ( choice < auction->highestBid || choice > MAX_TRANSACTION_AMOUNT));

	std::cin.ignore(10000, '\n');

	if(choice == 0) return { player, ActionType::Fold };
	else return { player, ActionType::Bid, choice };
}

void HumanCLIController::displayCard(RentableCard* card){
	Property* property = dynamic_cast<Property*>(card);
	Railroad* rail = dynamic_cast<Railroad*>(card);
	Utility* util = dynamic_cast<Utility*>(card);
	char pState = ' ';
	char mState = ' ';

	if(property != nullptr){
		pState = ' ';
		mState = ' ';
		char r0 = ' ';
		char r1 = ' ';
		auto rent = property->getRawRent();
		if(property->whoOwnsMe() == nullptr) pState = '*';
		if(property->getMortgageStatus()) mState = '*';

		if(property->getNumHouses() == 0 && property->checkIsColorSet()) r1 = '*';
		else if(property->getNumHouses() == 0 && property->whoOwnsMe() != nullptr) r0 = '*';
		std::print("\n {:.18} \n", "--------------------------------------");
		std::print("| {:<15}{} |\n", property->getName(), property->getColorSetId());
		std::print("|{:.18}|\n", "=====================================");
		std::print("|Price:{:>11} | {}\n", property->getPrice(), pState);
		std::print("|Mortgage:{:>8} | {}\n", property->getMortgageValue(), mState);
		std::print("|{:18}|\n", "");
		std::print("|Rent{:6}{:<7} | {}\n", "", "=> " + std::to_string(rent[0]), r0);
		std::print("|w/set{:5}{:<7} | {}\n", "", "=> " + std::to_string(rent[0]*2), r1);
		for(int i = 1; i < rent.size(); i++){
			char isActive = ' ';
			if(property->getNumHouses() == i) isActive = '*';
			std::print("|{} House{:3}{:<7} | {}\n", i, "", "=> " + std::to_string(rent[i]), isActive);
		}
		std::print("{:.20}\n", "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
	}
	else if(rail != nullptr){
		pState = ' ';
		mState = ' ';
		auto rent = rail->getRawRent();
		if(rail->whoOwnsMe() == nullptr) pState = '*';
		if(rail->getMortgageStatus()) mState = '*';
		std::print("\n {:.19} \n", "--------------------------------------");
		std::print("| {:<17} |\n", rail->getName());
		std::print("|{:.19}|\n", "=====================================");
		std::print("|Price:{:>12} | {}\n", rail->getPrice(), pState);
		std::print("|Mortgage:{:>9} | {}\n", rail->getMortgageValue(), mState);
		std::print("|{:19}|\n", "");
		std::print("|{:19}|\n", "Rent:");
		for(int i = 0; i < rent.size(); i++){
			char isActive = ' ';
			std::string plural = "";
			if(i > 0) plural = "s";
			std::print("|{} Railroad{:2}{:<6} |\n", i+1, plural, "=> " + std::to_string(rent[i]));
		}
		std::print("{:.21}\n", "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
	}
	else if(util != nullptr){
		pState = ' ';
		mState = ' ';
		auto mult = util->getRawMultiplier();
		std::cout << mult.size();
		if(util->whoOwnsMe() == nullptr) pState = '*';
		if(util->getMortgageStatus()) mState = '*';

		std::print("\n {:.19} \n", "--------------------------------------");
		std::print("| {:<17} |\n", util->getName());
		std::print("|{:.19}|\n", "=====================================");
		std::print("|Price:{:>12} | {}\n", util->getPrice(), pState);
		std::print("|Mortgage:{:>9} | {}\n", util->getMortgageValue(), mState);
		std::print("|{:19}|\n", "");
		std::print("|{:19}|\n", "Multiplier:");
		for(int i = 0; i < mult.size(); i++){
			char isActive = ' ';
			std::string plural = "";
			if(i > 0) plural = "s";
			std::print("|{} Util{:6}{:<6} |\n", i+1, plural, "=> " + std::to_string(mult[i]) + "x");
		}
		std::print("{:.21}\n", "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
	}
}

void HumanCLIController::chooseDisplay(Player* curPlayer){
	bool completed = false;
	std::vector<Player>& players = game.getPlayers();

	std::cout << "Choose Player:\n";

	if(!completed){
		int choice;
		std::cout << "\nDisplay Assets: \n";
		std::cout <<  "( 0 ) -> Exit\n";

		for(int i = 0; i < game.getPlayers().size(); i++){
			std::string isItMe = "";
			if(curPlayer == &players[i]) isItMe = " (you)";
			std::cout <<  "( " <<  i+1  << " ) -> "<< players[i].getName() << isItMe << "\n";
		}


		do {
			std::cout << "\nChoose Player > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > players.size());

		if(choice != 0) displayAssets(players[choice-1]);
		std::cin.ignore(10000, '\n');
	}
}

void HumanCLIController::displayAssets(Player& curPlayer) {
	bool completed = false;
	std::vector<Player>& players = game.getPlayers();
	Player* player = nullptr;

	if(!completed){
		int choice;
		std::cout << "\nDisplay Assets: \n";
		std::cout <<  "( 0 ) -> Exit\n";

		for(int i = 0; i < players.size(); i++){
			std::string isItMe = "";
			if(&curPlayer == &players[i]) isItMe = " (you)";
			std::cout <<  "( " <<  i+1  << " ) -> "<< players[i].getName() << isItMe << "\n";
		}


		do {
			std::cout << "\nChoose Player > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > players.size());

		if(choice != 0) player = &players[choice - 1];
		std::cin.ignore(10000, '\n');
	}

	Board& board = game.getBoard();
	int len = 0;

	// check if a valid player was chosen
	if(player == nullptr) return;

	std::cout << "Name: " << player->getName() << "\n";
	std::cout << "Balance: " << player->getBalance() << "\n";
	if(player->getGOJF() > 0) std::cout << "Num GOJF: " << player->getGOJF() << "\n";
	std::cout << "Location: " << board.cards[player->getLocation()]->getName() << "\n";
	if(player->isInJail()) std::cout << "IN JAIL\n";

	std::vector<Property*> personalProps = board.getPersonalProps(player);
	std::vector<Railroad*> personalRails = board.getPersonalRails(player);
	std::vector<Utility*> personalUtils = board.getPersonalUtils(player);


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
	if(personalRails.empty()){
		std::cout << "No Railroads Owned\n";
		len = 0;
	}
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
	if(personalUtils.empty()){
		std::cout << "No Utilities Owned\n";
		len = 0;
	}
	else {
		len = personalUtils.size();
		std::cout << "\nUtils: ("<< len << ")\n";
		std::cout << "Rent: x" << personalUtils[0]->getMultiplier(board) << "\n";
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

void HumanCLIController::display(){
	std::cout << "Game State:\n\n";
	std::print("{:<5} {:<17} {:<15} {:<4} {}\n", "Pos", "Card", "Owner", "Mtgd?", "Loc");
	std::print("{:.45}\n", "--------------------------------------------------------------------");


	std::vector<int> playerPositions;
	std::vector<Player>& players = game.getPlayers();
	Board& board = game.getBoard();

	for(int i = 0; i < players.size(); i++){
		playerPositions.push_back(players[i].getLocation());
	}

	for(int i = 0; i < board.cards.size(); i++){
		RentableCard* rentable = dynamic_cast<RentableCard*>(board.cards[i].get());

		if(rentable){
			std::string mort;
			std::string csId = "";
			Player* owner = rentable->whoOwnsMe();
			Property* isProp = dynamic_cast<Property*>(rentable);
			std::string ownerName;

			if(isProp){
				csId = ":" + std::to_string(isProp->getColorSetId());
			}

			if(rentable->getMortgageStatus()) mort = "Yes";
			else mort = "No";

			if(owner) ownerName = owner->getName(); 
			else ownerName = "x";

			std::print("{:<5} {:<17} {:<15} {:<4}", i, rentable->getName() + csId, ownerName, mort);
		}
		else {
			std::print("{:<5} {:<17} {:<15} {:<4}", i, board.cards[i]->getName(), "N/A", "N/A");
		}

		std::cout << "|";

		for(int pos = 0; pos < playerPositions.size(); pos++){
			if(playerPositions[pos] == i) std::cout << " *" << players[pos].getName();
		}

		std::cout << std::endl;
	}
}

#include "HumanCLIController.h"
#include "Game.h"
#include <iostream>
#include <map>
#include <print>
#include <string>

HumanCLIController::HumanCLIController(Game& game): PlayerController(game) {}

Action HumanCLIController::decide(Player *actor){
	Action chosenAction(actor);
	const std::vector<ActionType> legalActions = game.getLegalActions(actor);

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
	prompt += "(B)alance & Assets, (G)ame state";

	for(ActionType a: legalActions){
		switch (a){
			// ======== ONE OFF ACTIONS (non-standard prompt) ========
			case ActionType::AcceptTrade:
			case ActionType::RejectTrade: return acceptTrade(actor);

			case ActionType::FixNegBalance: return getOutOfBankruptcy(actor, legalActions);

			case ActionType::BuyProp:
			case ActionType::Auction: return buyProp(actor);

			case ActionType::Bid:
			case ActionType::Fold: return auctionTurn(actor);

			// ======== STANDARD ACTIONS ========
			case ActionType::BuildHouse:{
				prompt += ", buil(D)";
				canBuild = true;
				break;
			}
			case ActionType::SellHouse:{
				prompt += ", (S)ell";
				canSell = true;
				break;
			}
			case ActionType::Mortgage:{
				prompt += ", (M)ortgage";
				canMort = true;
				break;
			}
			case ActionType::Unmortgage:{
				prompt += ", (U)nmortgage";
				canUnmort = true;
				break;
			}
			case ActionType::ProposeTrade:{
				prompt += ", (T)rade";
				canProp = true;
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
				if(inJail) {
					prompt += "\nJAIL: ";

					if(canPay) prompt += std::format("\n(P)ay {} & Roll", JAIL_LEAVE_FEE);
					if(canGOJF) prompt += "\nuse goj(F) card";

					prompt += "\nor (Enter) to roll for doubles: ";
				}
				else prompt += ", or (Enter) to roll: ";

				break;
			}
			case ActionType::EndTurn:
				prompt += ", or (Enter) to end your turn: ";
				canEnd = true;
				break;

			default: break;
		}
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
		Property* prop = buildHouse(actor);
		if(prop != nullptr){
			chosenAction.type = ActionType::BuildHouse;
			chosenAction.target = prop;
		}
	}
	else if(canSell && (choice == "s" || choice == "S")){
		Property* prop = sellHouse(actor);
		if(prop != nullptr){
			chosenAction.type = ActionType::SellHouse;
			chosenAction.target = prop;
		}
	}
	else if(canMort && (choice == "m" || choice == "M")){
		RentableCard* card = mortgage(actor);
		if(card != nullptr){
			chosenAction.type = ActionType::Mortgage;
			chosenAction.target = card;
		}
	}
	else if(canUnmort && (choice == "u" || choice == "U")){
		RentableCard* card = unmortgage(actor);
		if(card != nullptr){
			chosenAction.type = ActionType::Unmortgage;
			chosenAction.target = card;
		}
	}
	else if(canProp && (choice == "t" || choice == "T")){
		auto offer = proposeTrade(actor);
		if(
			offer && (
			offer->give.size() ||
			offer->receive.size() ||
			offer->cash ||
			offer->gojf
			)
		)
		{
			chosenAction.type = ActionType::ProposeTrade;
			chosenAction.target = *offer;
		}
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

Action HumanCLIController::getOutOfBankruptcy(Player* player, const std::vector<ActionType> legalActions){
	std::string prompt = "";
	int count = 0;
	int mortNum = -1;
	int sellNum = -1;
	Action chosenAction(player);

	std::cout << "\nYou have a debt!\n";
	prompt = std::format("What would you like to do (balance: {}, liquid: {})\n(0) -> GIVE UP", player->getBalance(), player->getLiquid(game.getBoard()));

	for(ActionType legal: legalActions){
		switch(legal){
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
	else if(choice == mortNum){
		RentableCard* card = mortgage(player);
		if(card != nullptr){
			chosenAction.type = ActionType::Mortgage;
			chosenAction.target = card;
		}
	}
	else if(choice == sellNum){
		Property* prop = sellHouse(player);
		if(prop != nullptr){
			chosenAction.type = ActionType::SellHouse;
			chosenAction.target = prop;
		}
	}

	std::cin.ignore(10000, '\n');
	std::cout << "\n";
	return chosenAction;
}

Property* HumanCLIController::buildHouse(Player* curPlayer){
	bool completed = false;
	Board& board = game.getBoard();

	std::cout << "\n";
	std::vector<Property*> buildable = board.getPersonalBuildable(curPlayer);

	if(buildable.empty()){
		std::cout << "You don't have any buildable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nBuild Choices:";
		std::cout <<  "\n( 0 ) -> Exit";
		for(int i = 0; i < buildable.size(); i++){
			std::print("\n( {} ) -> {} = {} houses (-{})", i+1,
				buildable[i]->getName(),
				buildable[i]->getNumHouses(),
				buildable[i]->getPricePerHouse()
			);
		}
		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > buildable.size());

		std::cin.ignore(10000, '\n');
		if(choice != 0) return buildable[choice-1];
	}
	return nullptr;
}

Property* HumanCLIController::sellHouse(Player* curPlayer){
	bool completed = false;
	Board& board = game.getBoard();

	std::cout << "\n";
	std::vector<Property*> sellable = board.getPersonalSellable(curPlayer);

	if(sellable.empty()){
		std::cout << "You don't have any sellable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nSell Choices:";
		std::cout <<  "\n( 0 ) -> Exit";
		for(int i = 0; i < sellable.size(); i++){
			std::print("\n( {} ) -> {} = {} houses (+{})", i+1,
				sellable[i]->getName(),
				sellable[i]->getNumHouses(),
				sellable[i]->getPricePerHouse()
			);
		}

		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > sellable.size());

		std::cin.ignore(10000, '\n');
		if(choice != 0) return sellable[choice-1];
	}
	return nullptr;
}

RentableCard* HumanCLIController::mortgage(Player* curPlayer){
	bool completed = false;
	Board& board = game.getBoard();

	std::cout << "\n";
	std::vector<RentableCard*> mortgageable = board.getPersonalMortgageable(curPlayer);

	if(mortgageable.empty()){
		std::cout << "You don't have any mortgageable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nMortgage Choices: (bal = " << curPlayer->getBalance() << ")";
		std::cout <<  "\n( 0 ) -> Exit";
		for(int i = 0; i < mortgageable.size(); i++){
			std::print("\n( {} ) -> {} (+{})",
				i+1, mortgageable[i]->getName(),
				mortgageable[i]->getMortgageValue()
			);
		}
		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > mortgageable.size());

		std::cin.ignore(10000, '\n');
		if(choice != 0) return mortgageable[choice-1];
	}
	return nullptr;
}

RentableCard* HumanCLIController::unmortgage(Player* curPlayer){
	bool completed = false;
	Board& board = game.getBoard();

	std::cout << "\n";
	std::vector<RentableCard*> unmortgageable = board.getPersonalUnmortgageable(curPlayer);

	if(unmortgageable.empty()){
		std::cout << "You don't have any unmortgageable properties...\n";
		completed = true;
	}

	if(!completed){
		int choice;
		std::cout << "\nUnmortgage Choices: (bal = " << curPlayer->getBalance() << ")";
		std::cout <<  "\n( 0 ) -> Exit";
		for(int i = 0; i < unmortgageable.size(); i++){
			std::print("\n( {} ) -> {} (-{})",
				i+1, unmortgageable[i]->getName(),
				unmortgageable[i]->getMortgageValue()
			);
		}

		do {
			std::cout << "\nChoose Number > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > unmortgageable.size());

		std::cin.ignore(10000, '\n');
		if(choice != 0) return unmortgageable[choice-1];
	}
	return nullptr;
}


Action HumanCLIController::buyProp(Player* player){
	PropSelection selection;
	Action chosenAction(player);
	RentableCard* landedOn = dynamic_cast<RentableCard*>(game.getBoard().cards[player->getLocation()].get());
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

std::optional<TradeOffer> HumanCLIController::proposeTrade(Player* proposer){
	Board& board = game.getBoard();
	std::vector<Player*> players;
	TradeOffer offer;

	for(int i = 0; i < game.getPlayers().size(); i++){
		Player* player = &game.getPlayers()[i];
		if(player != proposer){
			players.push_back(player);
		}
	}

	Player* tradeWith;

	// ============ CHOOSE WHO TO TRADE WITH ============

	std::cout << "Who would you like to trade with?\n";

	std::cout << "(0) -> cancel\n";
	for(int i = 0; i < players.size(); i++){
		std::cout << "(" << i+1 << ") -> " << players[i]->getName() << "\n";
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
		return std::nullopt;
	}

	std::cin.ignore(10000, '\n');

	std::vector<RentableCard*> personalProps = board.getPersonalTradeable(proposer);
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

	// ============ GOJF Amount ============

	int numGOJF = 0;
	int proposerGOJF = proposer->getGOJF();
	int otherGOJF = tradeWith->getGOJF();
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

	// ============== Cash Amount ============

	int cash = 0;
	int myBalance = proposer->getBalance();
	int otherBalance = tradeWith->getBalance();

	std::cout << "Amount of money (negative for giving; positive for receiving):\n";
	std::cout << "You have: " << myBalance << "\n";
	std::cout << tradeWith->getName() << " has: " << otherBalance << "\n";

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
		offer.recepient = tradeWith;
		return offer;
	}
	
	std::cout << "\nTrade Cancelled.\n";
	return std::nullopt;
}

int HumanCLIController::bid(Player* player, Auction* auction){
	int choice;

	std::cout << "\n" << player->getName() << ": ";
	std::cout << "The bid is currently at: $" << auction->highestBid << "\n";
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
	return choice;
}

Action HumanCLIController::auctionTurn(Player* player){
	Auction* auction = game.getActiveAuction();
	if(auction == nullptr) return {};

	Action chosenAction(player);

	int amount = bid(chosenAction.player, auction);

	if(amount == 0) chosenAction.type = ActionType::Fold;
	else {
		chosenAction.type = ActionType::Bid;
		chosenAction.target = amount;
	}
	return chosenAction;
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

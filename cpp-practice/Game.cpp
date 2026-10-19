#include "Game.h"
#include "Constants.h"
#include <array>
#include <iostream>
#include <random>
#include <string>
#include <print>
#include <vector>
#include "Cards/RentableCard.h"

int getRandomInt(int min, int max);

Game::Game()
	:players{
		Player("Player 01"),
		Player("Player 02"),
		Player("Player 03"),
		Player("Player 04")
	}
{
	setup();
}

void Game::setup(){
	board.setup();
}

void Game::update(){
	// Reference; Kind of like a pointer but references the actual object so no need for ->
	Player& curPlayer = players[turn % NUM_PLAYERS];

	std::cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n";
	std::cout << curPlayer.name << ": ($" << curPlayer.getBalance() << ")\n";

	playTurn(curPlayer, false);
	numRolledDoubles = 0;

	checkBankrupt();

	playTurn(curPlayer, true);

	turn++;
}

void Game::getStandings(){
	std::vector<Player*> standings;
	for(Player& p: players){
		int net = p.getNet(board);
		std::cout << "\n\n\nNET: " << net << "  " << p.name;
		if(standings.empty()) standings.push_back(&p);
		else{
			bool added = false;
			for(int i = 0; i < standings.size(); i++){
				if(standings[i]->getNet(board) <= net){
					standings.insert(standings.begin()+i, &p);
					added = true;
					break;
				}
			}
			if(!added) standings.push_back(&p);
		}
	}

	for(int i = 0; i < standings.size(); i++){
		int tieOffset = 0;
		bool tie = false;

		if(i == 0) {
			std::cout << "\nYOUR CHAMPION IS " << standings[i]->name << ". CONGRATS!\n";
		}
		else if(i == 1) {
			std::cout << "2nd PLACE: " << standings[i]->name << ".\n";
		}
		else if(i == 2) {
			std::cout << "3rd PLACE: " << standings[i]->name << ".\n";
		}
		else {
			std::cout << i+1 << "th PLACE: " << standings[i]->name << ".\n";
		}
	}
}

void Game::checkBankrupt(){
	for(Player p: players){
		if(p.getBalance() < 0 && p.checkIfBankrupt(board)){
			std::cout << p.name << " WENT BANKRUPT! GAME OVER!!!\n";
			endGame();
			return;
		}

		while(p.getBalance() < 0){
			std::string choice;
			std::cout << "\nLooks like you're in a bit of debt (" << p.getBalance() << "):\n";
			std::cout << "(G)ive up, (B)alance & Assets, (S)ell Houses, (M)ortgage Properties: \n";
			std::getline(std::cin, choice);

			if(choice == "g" || choice == "G"){
				p.makeBankrupt();
				endGame();
			}
			else if(choice == "b" || choice == "B"){
				p.displayAssets(*this);
			}
			else if(choice == "s" || choice == "S"){
				p.sellHouse(board);
			}
			else if(choice == "m" || choice == "M"){
				p.mortgage(board);
			}
		}
	}
}

void Game::runAuction(RentableCard& card){
	int auctionTurn = turn;
	bool completed = false;
	bool valid = false;
	int bid = 1;
	int bidAttempt = 1;
	Player* highestBidder = nullptr;
	Player* auctionPlayer;
	std::string auctionPlayerName;
	std::vector<Player*> folded;


	std::cout << "Let's start the auction!\n";

	while(!completed) {
		auctionPlayer = &players[auctionTurn % NUM_PLAYERS];

		bool hasFolded = false;

		for(Player* foldPlayer: folded){
			if(auctionPlayer == foldPlayer){
				hasFolded = true;
				break;
			}
		}

		if(hasFolded){
			auctionTurn++;
			continue;
		}

		auctionPlayerName = auctionPlayer->name;
		std::cout << "The bid is currently $" << bid << "\n";
		std::cout << auctionPlayerName << " (balance: $" << auctionPlayer->getBalance() << ")\nWhat would you like to bid (0 for fold): ";

		// https://www.w3schools.com/cpp/cpp_input_validation.asp
		if(!(std::cin >> bidAttempt)){
			std::cout << "Invalid Input. Try Again\n\n";
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			continue;
		}

		if(bidAttempt == 0){
			std::cout << auctionPlayerName << " folded.\n";
			folded.push_back(auctionPlayer);
			auctionTurn++;
		}
		else if(bidAttempt <= bid){
			std::cout << "Bid Too Small. Try Again\n\n";
		}
		else {
			std::cout << auctionPlayerName << " bid " << bidAttempt << "\n";
			highestBidder = auctionPlayer;
			bid = bidAttempt;
			auctionTurn++;
		}

		if(auctionTurn - turn > NUM_PLAYERS-1 && folded.size() >= NUM_PLAYERS-1) completed = true;
	}

	// Auction Player won the auction!
	
	if(highestBidder){
		std::cout << "\nCongratulations!!! " << highestBidder->name << " won " << card.getName() << " for " << bid << "!\n";
		highestBidder->removeMoney(bid);
		card.changeOwnershipTo(highestBidder);
	}
	else std::cout << "\nNo one bid on this property. Returned to bank.\n";

	std::cin.ignore(10000, '\n');
}

bool Game::isOver(){
	return gameEnd;
}

void Game::endGame(){
	gameEnd = true;
}

int Game::getTurn(){
	return turn;
}

int Game::getLatestDiceRoll(){
	return latestDiceRoll;
}

void Game::setLatestDiceRoll(int roll){
	latestDiceRoll = roll;
}


Board& Game::getBoard() {
	return board;
}

void Game::display() {
	std::cout << "Game State:\n\n";
	std::print("{:<5} {:<17} {:<15} {:<4} {}\n", "Pos", "Card", "Owner", "Mtgd?", "Loc");
	std::print("{:.45}\n", "--------------------------------------------------------------------");


	std::vector<int> playerPositions;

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

			if(owner) ownerName = owner->name; 
			else ownerName = "x";

			std::print("{:<5} {:<17} {:<15} {:<4}", i, rentable->getName() + csId, ownerName, mort);
		}
		else {
			std::print("{:<5} {:<17} {:<15} {:<4}", i, board.cards[i]->getName(), "N/A", "N/A");
		}

		std::cout << "|";

		for(int pos = 0; pos < playerPositions.size(); pos++){
			if(playerPositions[pos] == i) std::cout << " *" << players[pos].name;
		}

		std::cout << std::endl;
	}
}

void Game::displayAssets(){
	Player& curPlayer = players[turn % NUM_PLAYERS];

	bool completed = false;

	std::cout << "Choose Player:\n";

	if(!completed){
		int choice;
		std::cout << "\nMortgage Choices: \n";
		std::cout <<  "( 0 ) -> Exit\n";

		for(int i = 0; i < players.size(); i++){
			std::string isItMe = "";
			if(&curPlayer == &players[i]) isItMe = " (you)";
			std::cout <<  "( " <<  i+1  << " ) -> "<< players[i].name << isItMe << "\n";
		}


		do {
			std::cout << "\nChoose Player > ";

			if(!(std::cin >> choice)){
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				choice = -1;
			}

		} while (choice < 0 || choice > players.size());

		if(choice != 0) players[choice-1].displayAssets(*this);
		std::cin.ignore(10000, '\n');
	}
}

void Game::playTurn(Player& player, bool finalDecision){
	bool finished = false;

	while(!finished && !gameEnd){
		std::string choice;
		bool inJail = player.isInJail();
		std::cout << "\nWhat action would you like to perform?\n";

		std::cout << "(B)alance & Assets, (G)ame state, buil(D), (S)ell, (M)ortgage, (U)nmortgage, (T)rade";

		if(!finalDecision){
			if(inJail){
				std::cout << "\nJAIL: (P)ay 50 & Roll";
				int numGetOutFree = player.getGetOutOfJailFree();
				if(numGetOutFree > 0){
					std::cout << ", use get out of jail (F)ree card (" << numGetOutFree << ")";
				}
				std::cout << " or (Enter) to roll for doubles: ";
			}
			else std::cout << ", or (Enter) to roll: ";
		}
		else {
			std::cout << ", or (Enter) to finish: ";
		}

		std::getline(std::cin, choice);

		if(choice.empty()){
			finished = true;
			if(!finalDecision){
				rollDice(player);
				if(numRolledDoubles != 0){
					finished = false;
				}
			}
		}
		else if(choice == "b" || choice == "B"){
			displayAssets();
		}
		else if(choice == "g" || choice == "G"){
			display();
		}
		else if(choice == "d" || choice == "D"){
			player.buildHouse(board);
		}
		else if(choice == "s" || choice == "S"){
			player.sellHouse(board);
		}
		else if(choice == "m" || choice == "M"){
			player.mortgage(board);
		}
		else if(choice == "u" || choice == "U"){
			player.unmortgage(board);
		}
		else if(choice == "t" || choice == "T"){
			player.trade(*this);
		}
		else if(!finalDecision && inJail && (choice == "p" || choice == "P")){
			player.removeMoney(JAIL_LEAVE_FEE);
			player.leaveJail();
			finished = true;
			rollDice(player);
		}
		else if(!finalDecision && inJail && (choice == "f" || choice == "F")){
			if(player.getGetOutOfJailFree() > 0){
				player.decGetOutOfJailFree();
				player.leaveJail();
				finished = true;
				rollDice(player);
			}
			else{
				std::cout << "You don't have any GOJF cards :(\n";
			}
		}
	}
}

void Game::rollDice(Player& player){
	int dice1, dice2;
	int loc;

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	latestDiceRoll = dice1 + dice2;

	std::cout << "You got " << dice1 << " and " << dice2 << std::endl;

	if(!player.isInJail()){
		if(dice1 == dice2){
			numRolledDoubles+=1;
			std::cout << "Doubles!\n";
		}
		else{
			numRolledDoubles = 0;
		}

		if(numRolledDoubles >= 3){
			std::cout << "That's a bit too lucky... GO TO JAIL\n";
			player.goToJail(board);
			numRolledDoubles = 0;
		}
		else{
			board.move(latestDiceRoll, player, *this);
		}
	}
	else {
		if(dice1 == dice2){
			std::cout << "Doubles!\n";
			player.leaveJail();
			board.move(latestDiceRoll, player, *this);
		}
		else{
			std::cout << "No doubles.\n";
			player.incRoundsInJail();

			if(player.getRoundsInJail() >= 3){
				std::cout << "You've been in jail too long! This isn't free housing!!\n";
				player.removeMoney(JAIL_LEAVE_FEE);
				player.leaveJail();

				std::cout << "\n" << board.cards[player.getLocation()]->getName() << "\n";
				
				board.move(latestDiceRoll, player, *this);
			}
			else {
				std::cout << "Looks like you're staying in jail for now...\n";
			}
		}
	}
}

int Game::getRandomInt(int min, int max){
	// https://en.cppreference.com/cpp/numeric/random/uniform_int_distribution
	// static allows it to persist for subsequent calls (gets rid of minor overhead of constantly instantiating a generator)
	static std::random_device rd;
	static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(min, max);

	return distrib(gen);
}

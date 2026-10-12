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
	},
	leaveJailAmount(50)
{
	setup();
}

void Game::setup(){
	board.setup();

	return;
}

void Game::update(){
	int dice1, dice2;
	int loc;
	bool rolled = false;

	// Reference; Kind of like a pointer but references the actual object so no need for ->
	Player& curPlayer = players[turn % NUM_PLAYERS];

	std::cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n";
	std::cout << curPlayer.name << ": ($" << curPlayer.getBalance() << ")\n";
	while(!rolled && !gameEnd){
		std::string choice;
		bool inJail = curPlayer.isInJail();
		std::cout << "\nWhat action would you like to perform?\n";

		std::cout << "(B)alance & Assets, (G)ame state, buil(D), (S)ell, (M)ortgage, (U)nmortgage, (T)rade";

		if(inJail) std::cout << "\nJAIL: (P)ay 50 & Roll or (Enter) to roll 3 times: ";
		else std::cout << ", or (Enter) to roll: ";

		std::getline(std::cin, choice);

		if(choice.empty()) rolled = true;
		else if(choice == "b" || choice == "B"){
			displayAssets();
		}
		else if(choice == "g" || choice == "G"){
			display();
		}
		else if(choice == "d" || choice == "D"){
			curPlayer.buildHouse(board);
		}
		else if(choice == "s" || choice == "S"){
			curPlayer.sellHouse(board);
		}
		else if(choice == "m" || choice == "M"){
			curPlayer.mortgage(board);
		}
		else if(choice == "u" || choice == "U"){
			curPlayer.unmortgage(board);
		}
		else if(choice == "t" || choice == "T"){
			curPlayer.trade(*this);
		}
		else if(inJail && (choice == "p" || choice == "P")){
			curPlayer.removeMoney(leaveJailAmount);
			curPlayer.leaveJail();
			rolled = true;
		}
	}

	if(!curPlayer.isInJail()){
		dice1 = getRandomInt(1, 6);
		dice2 = getRandomInt(1, 6);

		// used for utility rent
		latestDiceRoll = dice1 + dice2;

		std::cout << "You got " << dice1 << " and " << dice2 << std::endl;

		board.move(latestDiceRoll, &curPlayer);

		loc = curPlayer.getLocation();

		std::cout << "You are now at position: " << loc << "\n";

		board.resolve(loc, &curPlayer, this);
	}
	else {
		bool rolledDoubles = false;

		dice1 = getRandomInt(1, 6);
		dice2 = getRandomInt(1, 6);

		std::cout << "You got " << dice1 << " and " << dice2 << std::endl;

		if(dice1 == dice2){
			rolledDoubles = true;
			latestDiceRoll = dice1 + dice2;
			std::cout << "Doubles!\n";
		}
		else std::cout << "No doubles.\n";

		if(rolledDoubles){
			curPlayer.leaveJail();
			board.move(latestDiceRoll, &curPlayer);

			loc = curPlayer.getLocation();

			std::cout << "You are now at position: " << loc << "\n";

			board.resolve(loc, &curPlayer, this);
		}
		else{
			curPlayer.incRoundsInJail();

			if(curPlayer.getRoundsInJail() >= 3){
				std::cout << "You've been in jail too long! This isn't free housing!!\n";
				curPlayer.leaveJail();

				std::cout << "\n" << board.cards[curPlayer.getLocation()]->getName() << "\n";
				
				board.move(latestDiceRoll, &curPlayer);

				loc = curPlayer.getLocation();

				std::cout << "You are now at position: " << loc << "\n";

				board.resolve(loc, &curPlayer, this);
			}
			else {
				std::cout << "Looks like you're staying in jail for now...\n";
			}
		}
	}

	checkBankrupt();
	
	bool finished = false;
	while(!finished && !gameEnd){
		std::string choice;
		std::cout << "\nWhat action would you like to perform?\n";
		std::cout << "(B)alance & Assets, (G)ame state, buil(D), (S)ell, (M)ortgage, (U)nmortgage, (T)rade or (Enter) to finish: ";
		std::getline(std::cin, choice);

		if(choice.empty()) finished = true;
		else if(choice == "b" || choice == "B"){
			displayAssets();
		}
		else if(choice == "g" || choice == "G"){
			display();
		}
		else if(choice == "d" || choice == "D"){
			curPlayer.buildHouse(board);
		}
		else if(choice == "s" || choice == "S"){
			curPlayer.sellHouse(board);
		}
		else if(choice == "m" || choice == "M"){
			curPlayer.mortgage(board);
		}
		else if(choice == "u" || choice == "U"){
			curPlayer.unmortgage(board);
		}
		else if(choice == "t" || choice == "T"){
			curPlayer.trade(*this);
		}
	}

	turn++;

	return;
}

void Game::getStandings(){
	std::vector<Player*> standings;
	for(Player p: players){
		int net = p.getNet(board);
		if(standings.empty()) standings.push_back(&p);
		else{
			for(int i = 0; i < standings.size(); i++){
				if(standings[i]->getNet(board) >= net) standings.insert(standings.begin()+i, &p);
			}
		}
	}

	for(int i = 0; i < standings.size(); i++){
		if(i == 0) {
			std::cout << "YOUR CHAMPION IS " << standings[i]->name << ". CONGRATS!\n";
		}
		else if(i == 1) {
			std::cout << "2nd PLACE: " << standings[i]->name << ".\n";
		}
		else if(i == 0) {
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
		std::cout << auctionPlayerName << " what would you like to bid (0 for fold): ";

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
				csId = std::to_string(isProp->getColorSetId());
			}

			if(rentable->getMortgageStatus()) mort = "Yes";
			else mort = "No";

			if(owner) ownerName = owner->name; 
			else ownerName = "x";

			std::print("{:<5} {:<17} {:<15} {:<4}", i, rentable->getName() + ":" + csId, ownerName, mort);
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

int getRandomInt(int min, int max){
	// https://en.cppreference.com/cpp/numeric/random/uniform_int_distribution
	// static allows it to persist for subsequent calls (gets rid of minor overhead of constantly instantiating a generator)
	static std::random_device rd;
	static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(min, max);

	return distrib(gen);
}

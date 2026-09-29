#include "Game.h"
#include "Constants.h"
#include <array>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <print>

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
	while(!rolled){
		std::string choice;
		std::cout << "\nWhat action would you like to perform?\n";
		std::cout << "(B)alance & Assets, (G)ame state, buil(D), (S)ell, (M)ortgage, (U)nmortgage, or(Enter) to roll: ";
		std::getline(std::cin, choice);

		if(choice.empty()) rolled = true;
		else if(choice == "b" || choice == "B"){
			curPlayer.displayAssets(board);
		}
		else if(choice == "g" || choice == "G"){
			std::cout << "Game State...";
			board.display();
		}
		else if(choice == "d" || choice == "D"){
			curPlayer.buildHouse(board);
		}
		else if(choice == "s" || choice == "S"){
			curPlayer.sellHouse(board);
		}
		else if(choice == "m" || choice == "M"){
			std::cout << "Game State...";
		}
		else if(choice == "u" || choice == "U"){
			std::cout << "Game State...";
		}
	}

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	// used for utility rent
	latestDiceRoll = dice1 + dice2;

	std::cout << "You got " << dice1 << " and " << dice2 << std::endl;

	board.move(latestDiceRoll, &curPlayer);

	loc = curPlayer.getLocation();

	std::cout << "You are now at position: " << loc << "\n";

	board.resolve(loc, &curPlayer, this);

	bool finished = false;
	while(!finished){
		std::string choice;
		std::cout << "\nWhat action would you like to perform?\n";
		std::cout << "(B)alance & Assets, (G)ame state,\nbuil(D), (S)ell, (M)ortgage, (U)nmortgage\nor (Enter) to finish: ";
		std::getline(std::cin, choice);

		if(choice == "b" || choice == "B"){
			curPlayer.displayAssets(board);
		}
		else if(choice == "g" || choice == "G"){
			std::cout << "Game State...";
		}
		else if(choice.empty()) finished = true;
	}
	
	turn++;

	return;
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
	return false;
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
	std::print("{:<5} {:<10} {:<15} {:<6} {}\n", "Pos", "Card", "Owner", "Mtgd?", "Loc");
	std::print("{:.35}\n", "--------------------------------------------------------------------");
	for(int i = 0; i < board.cards.size(); i++){
		Property* prop = dynamic_cast<Property*>(board.cards[i].get());

		if(prop){
			std::print("{:<5} {:<10} {:<15} {:<6}", i, prop->getName(), prop->whoOwnsMe()->name, prop->getMortgageStatus());
		}
		std::print("{:<5} {:<10} {:<15} {:<6} {}", i, "","", "Mtgd?", "Loc");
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

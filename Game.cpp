#include "Game.h"
#include <iostream>
#include <random>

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
	std::string choice;
	int dice1, dice2;
	int loc;

	// Reference; Kind of like a pointer but references the actual object so no need for ->
	Player& curPlayer = players[turn % NUM_PLAYERS];

	std::cout << "\nRoll the dice " << curPlayer.name <<" (Press Enter): ";
	std::getline(std::cin, choice);

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	latestDiceRoll = dice1 + dice2;

	std::cout << "You got " << dice1 << " and " << dice2 << std::endl;

	board.move(latestDiceRoll, &curPlayer);

	loc = curPlayer.getLocation();

	std::cout << "You are now at position: " << loc << "\n";

	board.resolve(loc, &curPlayer, this);
	
	turn++;

	return;
}

bool Game::isOver(){
	return false;
}

int Game::getTurn(){
	return turn;
}

Board& Game::getBoard() {
	return board;
}

int getRandomInt(int min, int max){
	// https://en.cppreference.com/cpp/numeric/random/uniform_int_distribution
	// static allows it to persist for subsequent calls (gets rid of minor overhead of constantly instantiating a generator)
	static std::random_device rd;
	static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(min, max);

	return distrib(gen);
}

#include "Game.h"
#include <iostream>
#include <random>

int getRandomInt(int min, int max);

Game::Game(){
	setup();
}

void Game::setup(){
	board.setup();

	return;
}

void Game::update(){
	std::string choice;
	int dice1, dice2;

	std::cout << "\nRoll the dice (Press Enter): ";
	std::getline(std::cin, choice);

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	std::cout << "You got " << dice1 << " and " << dice2 << std::endl;

	return;
}
bool Game::isOver(){
	return false;
}

int getRandomInt(int min, int max){
	// https://en.cppreference.com/cpp/numeric/random/uniform_int_distribution
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);

	return distrib(gen);
}

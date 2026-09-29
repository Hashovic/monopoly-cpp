#include <cstring>
#include <iostream>
#include <string>
#include "Cards/Property.h"
#include "Game.h"

void test1(Game& game);

int main(int argc, char* argv[]){
	Game game;
	bool start = false;
	std::string choice;

	while(!start){
		std::cout << "<><><><> UofMopoly <><><><>\n" << "Would you like to play? (Y/n): ";
		std::getline(std::cin, choice);

		if(choice == "y" || choice == "Y" || choice.empty()){
			start = true;
			std::cout << "\nLet's Play!\n";
		}
		else if(choice == "n" || choice == "N"){
			std::cout << "\nWell then why did you run me :(\n";
			return 0;
		}
		else {
			std::cout << "\nWell that wasn't an option... try again!\n\n\n\n\n";
		}
	}

	if(argc > 1 && std::strcmp(argv[1], "1") == 0){
		test1(game);
	}

	while (!game.isOver()){
		game.update();
	}

	std::cout << "Game Over!";

	return 0;
}

void test1(Game& game){
	// Test with player 1
	Player& player1 = game.players[0];
	Player& player2 = game.players[1];
	Board& board = game.getBoard();

	Property* card1 = dynamic_cast<Property*>(board.cards[1].get());
	Property* card2 = dynamic_cast<Property*>(board.cards[3].get());

	// Player2 gets card1
	card1->resolve(&player1, &game);

	// shouldn't work
	player1.buildHouse(board);

	// Player1 get card2
	card2->resolve(&player1, &game);
	

	player1.buildHouse(board);
	player1.buildHouse(board);
	player1.buildHouse(board);

	player1.sellHouse(board);
	player1.sellHouse(board);

	// Player2 should pay 1 house rent
	card2->resolve(&player2, &game);

	// Player2 should pay 2 house rent
	card1->resolve(&player2, &game);

}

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

	Railroad* rail1 = dynamic_cast<Railroad*>(board.cards[5].get());
	Railroad* rail2 = dynamic_cast<Railroad*>(board.cards[15].get());
	Utility* util1 = dynamic_cast<Utility*>(board.cards[12].get());
	Utility* util2 = dynamic_cast<Utility*>(board.cards[28].get());

	// Player2 gets card1
	rail1->resolve(&player1, &game);
	util1->resolve(&player1, &game);

	rail1->display();
	util1->display();

	// rail 1 amount
	rail1->resolve(&player2, &game);
	
	rail2->resolve(&player1, &game);

	// rail 2 amount
	rail2->resolve(&player2, &game);

	util1->resolve(&player2, &game);
	
	util2->resolve(&player1, &game);

	// util 2 amount
	util2->resolve(&player2, &game);
}

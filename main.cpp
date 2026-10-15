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

	game.getStandings();

	std::cout << "\nGame Over!\n";

	return 0;
}

void test1(Game& game){
	// Test with player 1
	Player& player1 = game.players[0];
	Player& player2 = game.players[1];
	Player& player3 = game.players[2];
	Player& player4 = game.players[3];
	Board& board = game.getBoard();

	player1.addMoney(3000);
	player2.removeMoney(1440);
	player2.goToJail(board);
	player3.removeMoney(1400);
	player3.goToJail(board);
	player4.removeMoney(1420);
	player4.goToJail(board);

	game.getStandings();

	Property* prop1 = dynamic_cast<Property*>(board.cards[16].get());
	Property* prop2 = dynamic_cast<Property*>(board.cards[18].get());
	Property* prop3 = dynamic_cast<Property*>(board.cards[19].get());

	prop1->resolve(&player1, &game);
	prop2->resolve(&player1, &game);
	prop3->resolve(&player1, &game);
}

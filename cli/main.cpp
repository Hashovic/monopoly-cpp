#include "CLI.h"
#include <cstring>
#include <iostream>
#include <string>

void test1(Game& game);

int main(int argc, char** argv) {
	unsigned int seed = 0;
	if(argc > 3 && std::strcmp(argv[2], "s") == 0) seed = static_cast<unsigned int>(std::stoul(argv[3]));

	Game game = seed ? Game(seed) : Game();

	CLI cli = CLI(game);
	bool start = false;
	std::string choice;
	std::cout << "SEED: " << game.getSeed() << "\n";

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

	if(argc > 1 && std::strcmp(argv[1], "1") == 0) test1(game);
	
	while(!game.isOver()) cli.update();

	cli.getStandings();

	return 0;
}

void test1(Game& game){
	Player& player1 = game.getPlayers()[0];
	Player& player2 = game.getPlayers()[1];
	Player& player3 = game.getPlayers()[2];
	Player& player4 = game.getPlayers()[3];
	Board& board = game.getBoard();

	player1.addMoney(3000);
	player2.removeMoney(1240);
	player2.goToJail(board);
	player3.removeMoney(1200);
	player3.goToJail(board);
	player4.removeMoney(1220);
	player4.goToJail(board);

	Property* prop1 = dynamic_cast<Property*>(board.cards[16].get());
	Property* prop2 = dynamic_cast<Property*>(board.cards[18].get());
	Property* prop3 = dynamic_cast<Property*>(board.cards[19].get());
	Property* prop4 = dynamic_cast<Property*>(board.cards[23].get());
	Property* prop5 = dynamic_cast<Property*>(board.cards[24].get());
	Railroad* prop6 = dynamic_cast<Railroad*>(board.cards[25].get());


	prop1->purchase(&player1, board);
	prop2->purchase(&player1, board);
	prop3->purchase(&player1, board);
	prop4->purchase(&player2, board);
	prop5->purchase(&player3, board);
	prop6->purchase(&player4, board);
}

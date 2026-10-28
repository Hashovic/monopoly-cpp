#include "CLI.h"
#include <iostream>
#include <string>

int main() {
	Game game;
	CLI cli = CLI(game);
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
			start = false;
		}
		else {
			std::cout << "\nWell that wasn't an option... try again!\n\n\n\n\n";
		}
	}

	if(start){
		while(!game.isOver()){
			cli.update();
		}
	}

	return 0;
}

#include "Railroad.h"
#include <array>
#include <iostream>
#include "../Player.h"

Railroad::Railroad(
	std::string name,
	int price,
	std::array<int, NUM_RAILROADS> rent
):
	Card(name),
	price(price),
	rent(rent)
{}

void Railroad::resolve(Player *player, Game *game){
	if(!owner){
		bool selected = false;
		std::string choice;
		do {
			std::cout << "Would you like to (P)URCHASE or (A)UCTION this property: ";
			std::getline(std::cin, choice);

			if(choice == "P" || choice == "p") {
				std::cout << "Purchasing " << name << " for " << price << "...\n";
				selected = true;
				player->removeMoney(price);
			}
			else if(choice == "A" || choice == "a"){
				selected = true;
				std::cout << "\nAuction (Not Yet Implemented)\n";
			}
		} while(!selected);
	}
	else {
		if(owner == player){
			std::cout << "Looks like you landed on your own card!\n";
		}
		else if(isMortgaged){
			std::cout << "This railroad has been mortgaged.\n";
		}
		else {
			// CHECK OTHER RAILROADS
			// CHARGE BASED ON NUM RAILROADS OWNED
		}
	}
	return;
}

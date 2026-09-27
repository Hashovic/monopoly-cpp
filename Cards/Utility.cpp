#include "Utility.h"
#include <array>
#include <iostream>
#include "../Player.h"
#include "../Board.h"
#include "../Game.h"

Utility::Utility(
	std::string name,
	int price,
	std::array<int, NUM_UTIL> multiplier
):
	RentableCard(name, price),
	multiplier(multiplier)
{}


void Utility::resolve(Player *player, Game *game){
	Player *owner = whoOwnsMe();
	int price = getPrice();
	std::string name = getName();
	bool isMortgaged = getMortgageStatus();

	if(!owner){
		bool selected = false;
		std::string choice;
		do {
			std::cout << "Would you like to (P)URCHASE or (A)UCTION "<< getName() << ": ";
			std::getline(std::cin, choice);

			if(choice == "P" || choice == "p") {
				std::cout << "Purchasing " << name << " for " << price << "...\n";
				selected = true;
				player->removeMoney(price);
				changeOwnershipTo(player);
			}
			else if(choice == "A" || choice == "a"){
				selected = true;
				std::cout << "\n<><> Auction Time <><>\n";

				game->runAuction(*this);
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
			// Landed on opponent utility
			Board &board = game->getBoard();

			std::vector<Utility*>& utils = board.getUtilities();

			int numUtils = 0;

			for(Utility* utilPtr : utils){
				if (owner == utilPtr->whoOwnsMe()) numUtils++;

				player->giveMoneyTo(multiplier[numUtils-1]*game->getLatestDiceRoll(), *owner);
			} 
		}
	}
	return;
}

#include "Railroad.h"
#include <array>
#include <iostream>
#include "../Player.h"
#include "../Board.h"
#include "../Game.h"
#include "RentableCard.h"
#include <print>

Railroad::Railroad(
	std::string name,
	int price,
	std::array<int, NUM_RAILROADS> rent
):
	RentableCard(name, price),
	rent(rent)
{}

void Railroad::display(){
	char pState = ' ';
	char mState = ' ';
	if(whoOwnsMe() == nullptr) pState = '*';
	if(getMortgageStatus()) mState = '*';

	std::print("\n {:.19} \n", "--------------------------------------");
	std::print("| {:<17} |\n", getName());
	std::print("|{:.19}|\n", "=====================================");
	std::print("|Price:{:>12} | {}\n", getPrice(), pState);
	std::print("|Mortgage:{:>9} | {}\n", getMortgageValue(), mState);
	std::print("|{:19}|\n", "");
	std::print("|{:19}|\n", "Rent:");
	for(int i = 0; i < rent.size(); i++){
		char isActive = ' ';
		std::string plural = "";
		if(i > 0) plural = "s";
		std::print("|{} Railroad{:2}{:<6} |\n", i+1, plural, "=> " + std::to_string(rent[i]));
	}
	std::print("{:.21}\n", "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
}

void Railroad::resolve(Player *player, Game *game){
	Player *owner = whoOwnsMe();
	int price = getPrice();
	std::string name = getName();
	bool isMortgaged = getMortgageStatus();
	display();

	if(!owner){
		bool selected = false;
		std::string choice;
		do {
			std::cout << "Would you like to (P)urchase or (A)uction "<< getName() << ": ";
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
			// Landed on opponent railroad
			Board &board = game->getBoard();

			std::vector<Railroad*>& railroads = board.getRailroads();

			int numRails = 0;

			for(Railroad* railPtr : railroads){
				if (owner == railPtr->whoOwnsMe()) numRails++;
			}
			int rentAmount = rent[numRails - 1];
			player->giveMoneyTo(rentAmount, *owner);
		}
	}
	return;
}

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
	int price
):
	RentableCard(name, price),
	rent {25, 50, 100, 200}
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


int Railroad::getRentAmount(Game& game){
	std::vector<Railroad*>& railroads = game.getBoard().getRailroads();

	int numRails = 0;

	for(Railroad* railPtr : railroads){
		if (whoOwnsMe() == railPtr->whoOwnsMe()) numRails++;
	}
	return rent[numRails - 1];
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
		player->resetCommunityMulti();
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
			player->resetCommunityMulti();
			std::cout << "Looks like you landed on your own card!\n";
		}
		else if(isMortgaged){
			player->resetCommunityMulti();
			std::cout << "This railroad has been mortgaged.\n";
		}
		else {
			// Landed on opponent railroad
			std::cout << "You landed on " << owner->name << "'s railroad! Pay up!\n";

			player->giveMoneyTo(getRentAmount(*game)*(player->getCommunityMulti()), *owner);
			player->resetCommunityMulti();
		}
	}
	return;
}

#include "Utility.h"
#include <array>
#include <iostream>
#include "../Player.h"
#include "../Board.h"
#include "../Game.h"
#include <print>
#include <string>

Utility::Utility(
	std::string name,
	int price
):
	RentableCard(name, price),
	multiplier {4, 10}
{}


void Utility::display(){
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
	std::print("|{:19}|\n", "Multiplier:");
	for(int i = 0; i < multiplier.size(); i++){
		char isActive = ' ';
		std::string plural = "";
		if(i > 0) plural = "s";
		std::print("|{} Util{:6}{:<6} |\n", i+1, plural, "=> " + std::to_string(multiplier[i]) + "x");
	}
	std::print("{:.21}\n", "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
}


int Utility::getMultiplier(Game& game){
	std::vector<Utility*>& utils = game.getBoard().getUtilities();

	int numUtils = 0;

	for(Utility* utilPtr : utils){
		if (whoOwnsMe() == utilPtr->whoOwnsMe()) numUtils++;
	} 

	if(numUtils) return multiplier[numUtils-1];
	else return 0;
}

int Utility::getRentAmount(Game& game){
	return getMultiplier(game)*game.getLatestDiceRoll();
}

void Utility::resolve(Player *player, Game *game){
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
			std::cout << "Looks like you landed on your own card!\n";
			player->resetCommunityMulti();
		}
		else if(isMortgaged){
			std::cout << "This utility has been mortgaged.\n";
			player->resetCommunityMulti();
		}
		else {
			// Landed on opponent utility
			std::cout << "You landed on " << owner->name << "'s utility! Pay up!\n";

			if(player->getCommunityMulti() == 2) player->giveMoneyTo(game->getLatestDiceRoll()*multiplier[multiplier.size()-1], *owner);
			else player->giveMoneyTo(getRentAmount(*game), *owner);

			player->resetCommunityMulti();
		}
	}
	return;
}

#include "CommunityFromEach.h"
#include "../Player.h"
#include "../Game.h"
#include <iostream>

CommunityFromEach::CommunityFromEach(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityFromEach::makeDescription(){
	return "H";
}

void CommunityFromEach::resolve(Player *player, Game *game){
	Player *opponent;

	std::cout << "It's your birthday!\n";
	std::cout << "COLLECT $" << amount << " FROM EACH PLAYER.\n";


	for(int i = 0; i < game->players.size(); i++){
		opponent = &game->players[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(player != opponent){
			opponent->giveMoneyTo(amount, *player);
		}
	}
	return;
}

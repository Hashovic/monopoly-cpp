#include "CommunityFromEach.h"
#include "../Player.h"
#include "../Game.h"
#include <iostream>

CommunityFromEach::CommunityFromEach(std::string title, std::string desc, int amount):
	CommunityItem(title, desc), amount(amount){}


void CommunityFromEach::resolve(Player *player, Game *game){
	Player *opponent;

	std::cout << getDesc();
	std::cout << " COLLECT $" << amount << " FROM EACH PLAYER.\n";


	for(int i = 0; i < game->players.size(); i++){
		opponent = &game->players[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(player != opponent){
			opponent->giveMoneyTo(amount, *player);
		}
	}
	return;
}

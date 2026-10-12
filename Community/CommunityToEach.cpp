#include "CommunityToEach.h"
#include "../Player.h"
#include "../Game.h"
#include <iostream>

CommunityToEach::CommunityToEach(std::string title, std::string desc, int amount):
	CommunityItem(title, desc), amount(amount){}

void CommunityToEach::resolve(Player *player, Game *game){
	Player *opponent;

	std::cout << getDesc();
	std::cout << " GIVE $" << amount << " TO EACH PLAYER.\n";

	for(int i = 0; i < game->players.size(); i++){
		opponent = &game->players[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(player != opponent){
			player->giveMoneyTo(amount, *opponent);
		}
	}
	return;
}

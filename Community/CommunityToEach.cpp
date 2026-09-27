#include "CommunityToEach.h"
#include "../Player.h"
#include "../Game.h"
#include <iostream>

CommunityToEach::CommunityToEach(std::string title, int amount):
	CommunityItem(title), amount(amount){}

void CommunityToEach::resolve(Player *player, Game *game){
	Player *opponent;

	std::cout << "It's not your birthday!\n";
	std::cout << "GIVE $" << amount << " TO EACH PLAYER.\n";

	for(int i = 0; i < game->players.size(); i++){
		opponent = &game->players[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(player != opponent){
			player->giveMoneyTo(amount, *opponent);
		}
	}
	return;
}

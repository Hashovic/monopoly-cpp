#include "CommunityMoveTo.h"
#include "../Player.h"
#include <iostream>
#include "../Game.h"

CommunityMoveTo::CommunityMoveTo(std::string desc, int location):
	CommunityItem(desc), location(location){}


void CommunityMoveTo::resolve(Player *player, Game *game){
	Board& board = game->getBoard();
	std::cout << getDesc();
	std::cout << "\nADVANCE TO " << board.cards[location]->getName() << ".\n";
	std::cout << "If you pass GO, collect $200\n";

	int playerLoc = player->getLocation();

	if(playerLoc <= location){
		board.move(location - playerLoc, *player, *game);
	}
	else {
		board.move(location + NUM_CARDS - playerLoc, *player, *game);
	}

	return;
}

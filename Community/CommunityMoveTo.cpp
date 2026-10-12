#include "CommunityMoveTo.h"
#include "../Player.h"
#include <iostream>
#include "../Game.h"

CommunityMoveTo::CommunityMoveTo(std::string title, std::string desc, int location):
	CommunityItem(title, desc), location(location){}


void CommunityMoveTo::resolve(Player *player, Game *game){
	Board& board = game->getBoard();
	std::cout << getDesc();
	std::cout << "ADVANCE TO " << board.cards[location]->getName() << ".\n";
	std::cout << "If you pass GO, collect $200\n";

	int playerLoc = player->getLocation();

	if(playerLoc <= location){
		board.move(location - playerLoc, player);
	}
	else {
		board.move(location + NUM_CARDS - playerLoc, player);
	}

	return;
}

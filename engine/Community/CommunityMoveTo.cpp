#include "CommunityMoveTo.h"
#include "../Player.h"
#include "../Game.h"

CommunityMoveTo::CommunityMoveTo(std::string desc, int location):
	CommunityItem(desc), location(location){}


void CommunityMoveTo::resolve(Player &player, Game &game){
	Board& board = game.getBoard();
	int playerLoc = player.getLocation();

	if(playerLoc <= location) board.move(location - playerLoc, player, game);
	else board.move(location + NUM_CARDS - playerLoc, player, game);
}


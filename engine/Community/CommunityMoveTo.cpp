#include "CommunityMoveTo.h"
#include "../Player.h"
#include "../Game.h"

CommunityMoveTo::CommunityMoveTo(std::string desc, int location):
	CommunityItem(desc), location(location){}


ActionResult CommunityMoveTo::resolve(Player &player, Game &game){
	Board& board = game.getBoard();
	int playerLoc = player.getLocation();
	ActionResult ar1;

	if(playerLoc <= location) ar1 = board.move(location - playerLoc, player, game);
	else ar1 = board.move(location + NUM_CARDS - playerLoc, player, game);

	ActionResult ar2 = std::format("{} ADVANCE TO {}. IF YOU PASS GO, COLLECT ${}.", getDesc(), board.cards[location]->getName(), GO_MONEY);

	return ar1 + ar2;
}


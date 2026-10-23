#include "CommunityMoveBack.h"
#include "../Player.h"
#include "../Game.h"
#include "../Board.h"
#include "../Constants.h"
#include "../Cards/Card.h"

CommunityMoveBack::CommunityMoveBack(std::string desc, int spaces):
	CommunityItem(desc), spaces(spaces){}


void CommunityMoveBack::resolve(Player &player, Game &game){
	int newLoc = player.getLocation()-spaces;
	if(newLoc < 0) newLoc += NUM_CARDS;

	player.moveTo(newLoc);
	game.getBoard().cards[player.getLocation()]->resolve(player, game);
}


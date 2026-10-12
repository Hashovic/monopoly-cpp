#include "CommunityMoveBack.h"
#include "../Player.h"
#include <iostream>
#include "../Game.h"
#include "../Constants.h"

CommunityMoveBack::CommunityMoveBack(std::string title, std::string desc, int spaces):
	CommunityItem(title, desc), spaces(spaces){}


void CommunityMoveBack::resolve(Player *player, Game *game){
	std::cout << getDesc();
	std::cout << " MOVE BACK " << spaces << " SPACES.\n";

	int newLoc = player->getLocation()-spaces;
	if(newLoc < 0) newLoc += NUM_CARDS;

	player->moveTo(newLoc);

	return;
}

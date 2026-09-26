#include "CommunityMoveTo.h"
#include "../Player.h"
#include <iostream>
#include "../Game.h"

CommunityMoveTo::CommunityMoveTo(std::string title, int location):
	CommunityItem(title), location(location){}

std::string CommunityMoveTo::makeDescription(){
	return "H";
}

void CommunityMoveTo::resolve(Player *player, Game *game){


	std::cout << "Advance to " << game->getBoard().cards[location]->name << ".\n";
	std::cout << "If you pass GO, collect $200\n";

	player->moveTo(location);

	return;
}

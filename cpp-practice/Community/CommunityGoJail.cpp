#include "CommunityGoJail.h"
#include "../Player.h"
#include <iostream>
#include "../Game.h"

CommunityGoJail::CommunityGoJail(std::string desc):
	CommunityItem(desc){}


void CommunityGoJail::resolve(Player *player, Game *game){
	Board& board = game->getBoard();
	std::cout << getDesc();
	std::cout << "\nGO DIRECTLY TO JAIL. DO NOT PASS GO. DO NOT COLLECT $" << GO_MONEY << ".\n";

	player->goToJail(board);

	return;
}

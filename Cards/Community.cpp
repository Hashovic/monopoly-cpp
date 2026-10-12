#include "Community.h"
#include <iostream>
#include "../Board.h"
#include "../Game.h"
#include "../Constants.h"


Community::Community(std::string name):
	Card(name)
{
	setup();
}


void Community::setup(){}

void Community::resolve(Player *player, Game *game){
	std::cout << "You landed on a Community Chest!\n";
	std::cout << "Let's see what you got...\n\n";

	Board& board = game->getBoard();

	board.communityChest[board.getCommunityPointer() % NUM_COMMUNITY]->resolve(player, game);

	board.incCommunityPointer();
	return;
}


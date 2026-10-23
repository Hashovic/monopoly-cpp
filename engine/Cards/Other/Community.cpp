#include "Community.h"
#include "../../Game.h"

Community::Community(std::string name):
	Card(name){}


void Community::resolve(Player& player, Game& game){
	Board& board = game.getBoard();

	board.communityChest[board.getCommunityPointer() % NUM_COMMUNITY]->resolve(player, game);

	board.incCommunityPointer();
}

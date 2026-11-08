#include "Community.h"
#include "../../Game.h"

Community::Community(std::string name):
	Card(name){}


std::vector<ActionResult> Community::resolve(Player& player, Game& game){
	Board& board = game.getBoard();

	std::vector<ActionResult> ar = board.communityChest[board.getCommunityPointer() % NUM_COMMUNITY]->resolve(player, game);

	board.incCommunityPointer();

	return ar;
}

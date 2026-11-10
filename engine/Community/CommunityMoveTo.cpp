#include "CommunityMoveTo.h"
#include "../Player.h"
#include "../Game.h"
#include <format>

CommunityMoveTo::CommunityMoveTo(std::string desc, int location):
	CommunityItem(desc), location(location){}


std::vector<ActionResult> CommunityMoveTo::resolve(Player &player, Game &game){
	Board& board = game.getBoard();
	int playerLoc = player.getLocation();

	std::vector<ActionResult> ar2;

	std::vector<ActionResult> ar = {{
		true, std::format("{} ADVANCE TO {}. IF YOU PASS GO, COLLECT ${}.", getDesc(), board.cards[location]->getName(), GO_MONEY), true
	}};

	if(playerLoc <= location) ar2 = board.move(location - playerLoc, player, game);
	else ar2 = board.move(location + NUM_CARDS - playerLoc, player, game);

	ar.insert(ar.end(), ar2.begin(), ar2.end());

	return ar;
}


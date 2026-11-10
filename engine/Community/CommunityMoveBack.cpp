#include "CommunityMoveBack.h"
#include "../Player.h"
#include "../Game.h"
#include "../Board.h"
#include "../Constants.h"
#include "../Cards/Card.h"
#include <format>

CommunityMoveBack::CommunityMoveBack(std::string desc, int spaces):
	CommunityItem(desc), spaces(spaces){}


std::vector<ActionResult> CommunityMoveBack::resolve(Player &player, Game &game){
	int newLoc = player.getLocation()-spaces;
	if(newLoc < 0) newLoc += NUM_CARDS;

	std::vector<ActionResult> ar;
	std::vector<ActionResult> ar2;

	player.moveTo(newLoc);
	ar.push_back({
		true, std::format("{} MOVE BACK {} SPACES.", getDesc(), spaces), true
	});

	ar2 = game.getBoard().cards[player.getLocation()]->resolve(player, game);

	ar.insert(ar.end(), ar2.begin(), ar2.end());

	return ar;
}


#include "CommunityMoveToRail.h"
#include "../Player.h"
#include <vector>
#include "../Game.h"
#include <format>

CommunityMoveToRail::CommunityMoveToRail(std::string desc):
	CommunityItem(desc){}


std::vector<ActionResult> CommunityMoveToRail::resolve(Player &player, Game &game){
	Board& board = game.getBoard();
	int playerLoc = player.getLocation();
	std::vector<ActionResult> ar2;

	std::vector<int> locations;
	int location;

	for(int i = 0; i < board.cards.size(); i++){
		Railroad* isRail = dynamic_cast<Railroad*>(board.cards[i].get());
		if(isRail) locations.push_back(i);
	}

	bool found = false;
	while(!found){
		playerLoc += 1;
		playerLoc %= NUM_CARDS;

		for(int loc: locations){
			if(playerLoc == loc){
				location = loc;
				found = true;
			}
		}
	}

	playerLoc = player.getLocation();
	player.setCommunityMulti();

	std::vector<ActionResult> ar = {{
		true, std::format("{} ADVANCE TO THE NEAREST RAILROAD.\nIF UNOWNED YOU MAY BUY IT.\nIF OWNED PAY OWNER TWICE THE RENT THEY ARE OTHERWISE DUE.", getDesc()), true
	}};

	if(playerLoc <= location) ar2 = board.move(location - playerLoc, player, game);
	else ar2 = board.move(location + NUM_CARDS - playerLoc, player, game);

	ar.insert(ar.end(), ar2.begin(), ar2.end());

	return ar;
}


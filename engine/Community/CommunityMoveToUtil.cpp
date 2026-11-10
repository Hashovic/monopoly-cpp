#include "CommunityMoveToUtil.h"
#include "../Player.h"
#include <vector>
#include "../Game.h"
#include <format>

CommunityMoveToUtil::CommunityMoveToUtil(std::string desc):
	CommunityItem(desc){}


std::vector<ActionResult> CommunityMoveToUtil::resolve(Player &player, Game &game){
	Board& board = game.getBoard();
	int playerLoc = player.getLocation();
	std::vector<ActionResult> ar2;

	std::vector<int> locations;
	int location;

	for(int i = 0; i < board.cards.size(); i++){
		Utility* isUtil = dynamic_cast<Utility*>(board.cards[i].get());
		if(isUtil) locations.push_back(i);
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

	int dice1 = game.getRandomInt(1, 6);
	int dice2 = game.getRandomInt(1, 6);


	game.setLatestDiceRoll(dice1 + dice2);
	player.setCommunityMulti();

	std::vector<ActionResult> ar = {{
		true, std::format("{} ADVANCE TO THE NEAREST UTILITY.\nIF UNOWNED YOU MAY BUY IT.\nIF OWNED, ROLL THE DICE AND PAY OWNER 10x WHAT IS THROWN.", getDesc()), true
	}};

	if(playerLoc <= location) ar2 = board.move(location - playerLoc, player, game);
	else ar2 = board.move(location + NUM_CARDS - playerLoc, player, game);

	ar.insert(ar.end(), ar2.begin(), ar2.end());

	return ar;
}


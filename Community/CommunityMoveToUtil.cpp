#include "CommunityMoveToUtil.h"
#include "../Player.h"
#include <iostream>
#include <vector>
#include "../Game.h"

CommunityMoveToUtil::CommunityMoveToUtil(std::string desc):
	CommunityItem(desc){}


void CommunityMoveToUtil::resolve(Player *player, Game *game){
	Board& board = game->getBoard();
	std::cout << getDesc();
	std::cout << " ADVANCE TO THE NEAREST UTILITY.\nIF UNOWNED YOU MAY BUY IT.\nIF OWNED, ROLL THE DICE AND PAY OWNER 10x WHAT IS THROWN.\n";

	int playerLoc = player->getLocation();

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

	playerLoc = player->getLocation();

	std::cout << "Rolling Dice...\n";
	int dice1 = game->getRandomInt(1, 6);
	int dice2 = game->getRandomInt(1, 6);

	game->setLatestDiceRoll(dice1 + dice2);
	player->setCommunityMulti();

	if(playerLoc <= location){
		board.move(location - playerLoc, *player, *game);
	}
	else {
		board.move(location + NUM_CARDS - playerLoc, *player, *game);
	}

	return;
}

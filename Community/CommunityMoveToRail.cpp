#include "CommunityMoveToRail.h"
#include "../Player.h"
#include <iostream>
#include <vector>
#include "../Game.h"

CommunityMoveToRail::CommunityMoveToRail(std::string desc):
	CommunityItem(desc){}


void CommunityMoveToRail::resolve(Player *player, Game *game){
	Board& board = game->getBoard();
	std::cout << getDesc();
	std::cout << " ADVANCE TO THE NEAREST RAILROAD.\nIF UNOWNED YOU MAY BUY IT.\nIF OWNED PAY OWNER TWICE THE RENT THEY ARE OTHERWISE DUE\n";

	int playerLoc = player->getLocation();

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

	playerLoc = player->getLocation();

	player->setCommunityMulti();
	if(playerLoc <= location){
		board.move(location - playerLoc, *player, *game);
	}
	else {
		board.move(location + NUM_CARDS - playerLoc, *player, *game);
	}

	return;
}

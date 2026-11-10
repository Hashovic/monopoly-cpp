#include "CommunityFromEach.h"
#include "../Player.h"
#include "../Game.h"
#include <format>

CommunityFromEach::CommunityFromEach(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}


std::vector<ActionResult> CommunityFromEach::resolve(Player &player, Game &game){
	Player* otherPlayer;

	for(int i = 0; i < game.getPlayers().size(); i++){
		otherPlayer = &game.getPlayers()[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(&player != otherPlayer){
			otherPlayer->giveMoneyTo(amount, player);
		}
	}
	return {{
		true, std::format("{} COLLECT ${} FROM EACH PLAYER.", getDesc(), amount), true
	}};
}

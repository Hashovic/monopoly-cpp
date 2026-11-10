#include "CommunityToEach.h"
#include "../Player.h"
#include "../Game.h"
#include <format>

CommunityToEach::CommunityToEach(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}

std::vector<ActionResult> CommunityToEach::resolve(Player &player, Game &game){
	Player *opponent;

	for(int i = 0; i < game.getPlayers().size(); i++){
		opponent = &game.getPlayers()[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(&player != opponent) player.giveMoneyTo(amount, *opponent);
	}

	return {{
		true, std::format("{} GIVE ${} TO EACH PLAYER", getDesc(), amount), true
	}};
}


#include "CommunityToEach.h"
#include "../Player.h"
#include "../Game.h"

CommunityToEach::CommunityToEach(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}

void CommunityToEach::resolve(Player &player, Game &game){
	Player *opponent;

	for(int i = 0; i < game.getPlayers().size(); i++){
		opponent = &game.getPlayers()[i];

		// Check if addresses are the same, if they are then don't do transaction
		if(&player != opponent) player.giveMoneyTo(amount, *opponent);
	}
}


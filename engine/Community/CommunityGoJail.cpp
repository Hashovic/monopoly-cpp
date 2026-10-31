#include "CommunityGoJail.h"
#include "../Player.h"
#include "../Game.h"

CommunityGoJail::CommunityGoJail(std::string desc):
	CommunityItem(desc){}


ActionResult CommunityGoJail::resolve(Player &player, Game &game){
	player.goToJail(game.getBoard());

	return {
		std::format("{} GO DIRECTLY TO JAIL. DO NOT PASS GO. DO NOT COLLECT ${}.", getDesc(), GO_MONEY)
	};
}


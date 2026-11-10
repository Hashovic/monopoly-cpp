#include "CommunityGoJail.h"
#include "../Player.h"
#include "../Game.h"
#include <format>

CommunityGoJail::CommunityGoJail(std::string desc):
	CommunityItem(desc){}


std::vector<ActionResult> CommunityGoJail::resolve(Player &player, Game &game){
	player.goToJail(game.getBoard());

	return {{
		true, std::format("{} GO DIRECTLY TO JAIL. DO NOT PASS GO. DO NOT COLLECT ${}.", getDesc(), GO_MONEY), true
	}};
}


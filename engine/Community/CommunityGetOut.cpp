#include "CommunityGetOut.h"
#include "../Player.h"
#include <format>

CommunityGetOut::CommunityGetOut(std::string desc):
	CommunityItem(desc){}


std::vector<ActionResult> CommunityGetOut::resolve(Player &player, Game &game){
	player.incGOJF();

	return {{
		true, std::format("{} GET OUT OF JAIL FREE. SAVE THIS FOR LATER!.", getDesc()), true
	}};
}


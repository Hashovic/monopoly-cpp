#include "CommunityGetOut.h"
#include "../Player.h"

CommunityGetOut::CommunityGetOut(std::string desc):
	CommunityItem(desc){}


ActionResult CommunityGetOut::resolve(Player &player, Game &game){
	player.incGOJF();

	return {
		std::format("{} GET OUT OF JAIL FREE. SAVE THIS FOR LATER!.", getDesc())
	};
}


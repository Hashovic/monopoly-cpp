#include "CommunityGetOut.h"
#include "../Player.h"

CommunityGetOut::CommunityGetOut(std::string desc):
	CommunityItem(desc){}


void CommunityGetOut::resolve(Player &player, Game &game){
	player.incGOJF();
}


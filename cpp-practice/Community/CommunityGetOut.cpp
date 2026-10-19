#include "CommunityGetOut.h"
#include "../Player.h"
#include <iostream>

CommunityGetOut::CommunityGetOut(std::string desc):
	CommunityItem(desc){}


void CommunityGetOut::resolve(Player *player, Game *game){
	std::cout << getDesc();
	std::cout << "GET OUT OF JAIL FREE. SAVE THIS FOR LATER!";

	player->incGetOutOfJailFree();
}

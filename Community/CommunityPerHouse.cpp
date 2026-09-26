#include "CommunityPerHouse.h"
#include "../Player.h"

CommunityPerHouse::CommunityPerHouse(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityPerHouse::makeDescription(){
	return "H";
}

void CommunityPerHouse::resolve(Player *player, Game *game){
	return;
}

#include "CommunityTake.h"
#include "../Player.h"

CommunityTake::CommunityTake(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityTake::makeDescription(){
	return "H";
}

void CommunityTake::resolve(Player *player){
	return;
}

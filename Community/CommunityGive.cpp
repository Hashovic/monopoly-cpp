#include "CommunityGive.h"
#include "../Player.h"

CommunityGive::CommunityGive(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityGive::makeDescription(){
	return "H";
}

void CommunityGive::resolve(Player *player){
	return;
}

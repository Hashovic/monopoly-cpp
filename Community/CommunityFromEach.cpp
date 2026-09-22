#include "CommunityFromEach.h"
#include "../Player.h"

CommunityFromEach::CommunityFromEach(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityFromEach::makeDescription(){
	return "H";
}

void CommunityFromEach::resolve(Player *player){
	return;
}

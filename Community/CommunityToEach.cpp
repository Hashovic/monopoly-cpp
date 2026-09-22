#include "CommunityToEach.h"
#include "../Player.h"

CommunityToEach::CommunityToEach(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityToEach::makeDescription(){
	return "H";
}

void CommunityToEach::resolve(Player *player){
	return;
}

#include "Sample.h"
#include "../Player.h"

Sample::Sample(std::string title):
	CommunityItem(title){}

std::string Sample::makeDescription(){
	return "H";
}

void Sample::resolve(Player *player){
	return;
}

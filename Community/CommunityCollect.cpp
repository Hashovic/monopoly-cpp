#include "CommunityCollect.h"
#include "../Player.h"
#include <iostream>

CommunityCollect::CommunityCollect(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityCollect::makeDescription(){
	return "H";
}

void CommunityCollect::resolve(Player *player, Game *game){
	std::cout << "You helped a neighbor bring in the groceries. She made you lunch to say thanks!\n";
	std::cout << "COLLECT $" << amount << ".\n";
	return;
}

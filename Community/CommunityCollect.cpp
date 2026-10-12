#include "CommunityCollect.h"
#include "../Player.h"
#include <iostream>

CommunityCollect::CommunityCollect(std::string title, std::string desc, int amount):
	CommunityItem(title, desc), amount(amount){}


void CommunityCollect::resolve(Player *player, Game *game){
	std::cout << getDesc();
	std::cout << " COLLECT $" << amount << ".\n";

	player->addMoney(amount);
}

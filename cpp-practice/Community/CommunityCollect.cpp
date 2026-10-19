#include "CommunityCollect.h"
#include "../Player.h"
#include <iostream>

CommunityCollect::CommunityCollect(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}


void CommunityCollect::resolve(Player *player, Game *game){
	std::cout << getDesc();
	std::cout << " COLLECT $" << amount << ".\n";

	player->addMoney(amount);
}

#include "CommunityPay.h"
#include "../Player.h"
#include <iostream>

CommunityPay::CommunityPay(std::string title, std::string desc, int amount):
	CommunityItem(title, desc), amount(amount){}


void CommunityPay::resolve(Player *player, Game *game){
	std::cout << getDesc();
	std::cout << " PAY $" << amount << ".\n";

	player->removeMoney(amount);
}

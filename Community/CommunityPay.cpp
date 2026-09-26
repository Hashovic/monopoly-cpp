#include "CommunityPay.h"
#include "../Player.h"
#include <iostream>

CommunityPay::CommunityPay(std::string title, int amount):
	CommunityItem(title), amount(amount){}

std::string CommunityPay::makeDescription(){
	return "H";
}

void CommunityPay::resolve(Player *player, Game *game){
	std::cout << "You buy a few bags of cookies from the school bake sale!\n";
	std::cout << "PAY $" << amount << ".\n";

	player->removeMoney(amount);

	return;
}

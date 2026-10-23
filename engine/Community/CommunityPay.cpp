#include "CommunityPay.h"
#include "../Player.h"

CommunityPay::CommunityPay(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}


void CommunityPay::resolve(Player &player, Game &game){
	player.removeMoney(amount);
}


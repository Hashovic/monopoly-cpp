#include "CommunityCollect.h"
#include "../Player.h"

CommunityCollect::CommunityCollect(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}


void CommunityCollect::resolve(Player &player, Game &game){
	player.addMoney(amount);
}

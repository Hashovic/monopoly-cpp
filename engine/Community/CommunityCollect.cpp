#include "CommunityCollect.h"
#include "../Player.h"
#include <format>

CommunityCollect::CommunityCollect(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}


std::vector<ActionResult> CommunityCollect::resolve(Player &player, Game &game){
	player.addMoney(amount);
	return {{
		true, std::format("{} COLLECT ${}.", getDesc(), amount), true
	}};
}

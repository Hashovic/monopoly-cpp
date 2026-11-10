#include "CommunityPay.h"
#include "../Player.h"
#include <format>

CommunityPay::CommunityPay(std::string desc, int amount):
	CommunityItem(desc), amount(amount){}


std::vector<ActionResult> CommunityPay::resolve(Player &player, Game &game){
	player.removeMoney(amount);

	return {{ true, std::format("{} PAY ${}.", getDesc(), amount), true }};
}


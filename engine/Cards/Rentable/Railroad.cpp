#include "Railroad.h"
#include <format>
#include <string>
#include <vector>
#include "../../Game.h"

Railroad::Railroad(std::string name, int price):
	RentableCard(name, price),
	rent {25, 50, 100, 200}
{}

int Railroad::getRentAmount(Game& game){
	std::vector<Railroad*>& railroads = game.getBoard().getRailroads();

	int numRails = 0;

	for(Railroad* railPtr : railroads){
		if (whoOwnsMe() == railPtr->whoOwnsMe()) numRails++;
	}
	return rent[numRails - 1];
}

std::array<int, NUM_RAILROADS> Railroad::getRawRent(){
	return rent;
}

ActionResult Railroad::resolve(Player& player, Game& game){
	Player* owner = whoOwnsMe();
	bool isMortgaged = getMortgageStatus();

	if(owner == nullptr) return ActionResult("UNOWNED");

	if(owner == &player || isMortgaged){
		player.resetCommunityMulti();
		return ActionResult("owned by you");
	}
	else {
		player.giveMoneyTo(getRentAmount(game)*(player.getCommunityMulti()), *owner);
		player.resetCommunityMulti();
		return ActionResult(std::format("owned by {}", owner->getName()));
	}
}

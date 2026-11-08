#include "Utility.h"
#include "../../Board.h"
#include "../../Game.h"
#include <format>

Utility::Utility(
	std::string name,
	int price
):
	RentableCard(name, price),
	multiplier {4, 10}
{}


int Utility::getMultiplier(Board& board){
	std::vector<Utility*>& utils = board.getUtilities();

	int numUtils = 0;

	for(Utility* util : utils){
		if (whoOwnsMe() == util->whoOwnsMe()) numUtils++;
	} 

	if(numUtils) return multiplier[numUtils-1];
	else return 0;
}

int Utility::getRentAmount(Game& game){
	return getMultiplier(game.getBoard())*game.getLatestDiceRoll();
}

std::array<int, NUM_UTIL> Utility::getRawMultiplier(){
	return multiplier;
}

std::vector<ActionResult> Utility::resolve(Player& player, Game& game){
	Player* owner = whoOwnsMe();
	bool isMortgaged = getMortgageStatus();
	ActionResult ar;

	if(owner == nullptr) return { getName() + " is avaiable for purchase" };

	if(owner == &player || isMortgaged) {
		player.resetCommunityMulti();
		ar = { "owned by you" };
	}
	else {
		if(player.getCommunityMulti() == 2) player.giveMoneyTo(game.getLatestDiceRoll()*multiplier[multiplier.size()-1], *owner);
		else player.giveMoneyTo(getRentAmount(game), *owner);

		player.resetCommunityMulti();
		ar = { std::format("owned by {}", owner->getName()) };
	}
	return { ar };
}

#include "Utility.h"
#include "../../Board.h"
#include "../../Game.h"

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

	if(owner == nullptr) return {{ true, getName() + " is avaiable for purchase", true }};

	if(owner == &player || isMortgaged) {
		ar = { true, "owned by you", true };
	}
	else {
		if(player.getCommunityMulti() == 2) ar = player.giveMoneyTo(game.getLatestDiceRoll()*multiplier.back(), *owner);
		else ar = player.giveMoneyTo(getRentAmount(game), *owner);
	}

	player.resetCommunityMulti();
	return { ar };
}

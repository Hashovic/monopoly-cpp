#include "CommunityPerHouseHotel.h"
#include "../Player.h"
#include "../Game.h"
#include <format>

CommunityPerHouseHotel::CommunityPerHouseHotel(std::string desc, int amountHouse, int amountHotel):
	CommunityItem(desc), amountHouse(amountHouse), amountHotel(amountHotel){}


std::vector<ActionResult> CommunityPerHouseHotel::resolve(Player &player, Game &game){
	Board& board = game.getBoard();
	int cost = 0;

	std::vector<Property*> props = board.getPersonalProps(&player);
	int totalHouses = 0;
	int totalHotels = 0;


	for(Property* prop: props){
		int numHouses = prop->getNumHouses();

		if(numHouses == MAX_HOUSES){
			cost += amountHotel;
			totalHotels += 1;
		}
		else if(numHouses > 0){
			cost += amountHouse * numHouses;
			totalHouses += numHouses;
		}
	}

	if(cost > 0){
		player.removeMoney(cost);
	}

	return {{
		true, std::format("{} FOR EACH HOUSE PAY ${}, FOR EACH HOTEL PAY ${}\n", getDesc(), amountHouse, amountHotel), true
	}};
}

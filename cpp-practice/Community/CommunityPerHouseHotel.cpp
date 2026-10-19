#include "CommunityPerHouseHotel.h"
#include "../Player.h"
#include "../Board.h"
#include "../Game.h"
#include "../Cards/Property.h"
#include <vector>
#include "../Constants.h"
#include <iostream>

CommunityPerHouseHotel::CommunityPerHouseHotel(std::string desc, int amountHouse, int amountHotel):
	CommunityItem(desc), amountHouse(amountHouse), amountHotel(amountHotel){}


void CommunityPerHouseHotel::resolve(Player *player, Game *game){
	std::cout << getDesc();
	std::cout << "\nFOR EACH HOUSE PAY " << amountHouse << ",\n";
	std::cout << "FOR EACH HOTEL PAY " << amountHotel << ".\n";
	Board& board = game->getBoard();
	int cost = 0;

	std::vector<Property*> props = board.getPersonalProps(player);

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

	std::cout << "Looks like you have " << totalHouses << " houses and " << totalHotels << " hotels.\n";
	if(cost > 0){
		std::cout << "You will be charged " << cost << ". sorry lol\n";
	}
	else {
		std::cout << "Looks like you're getting out of this one scot-free!\n";
	}

	return;
}

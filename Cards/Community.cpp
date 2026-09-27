#include "Community.h"
#include <iostream>
#include <memory>
#include <random>
#include <algorithm>
#include "../Community/CommunityCollect.h"
#include "../Community/CommunityFromEach.h"
#include "../Community/CommunityMoveTo.h"
#include "../Community/CommunityPay.h"
#include "../Community/CommunityPerHouseHotel.h"
#include "../Community/CommunityToEach.h"
#include "../Constants.h"


Community::Community(std::string name):
	Card(name)
{
	setup();
}


void Community::setup(){
	communityChest = {
		std::make_unique<CommunityCollect>("Title 01", 100),
		std::make_unique<CommunityCollect>("Title 02", 50),
		std::make_unique<CommunityCollect>("Title 03", 10),
		std::make_unique<CommunityPay>("Title 04", 50),
		std::make_unique<CommunityFromEach>("Title 05", 10),
		std::make_unique<CommunityCollect>("Title 06", 20),
		std::make_unique<CommunityCollect>("Title 07", 100),
		std::make_unique<CommunityCollect>("Title 08", 100),
		std::make_unique<CommunityPay>("Title 09", 100),
		std::make_unique<CommunityCollect>("Title 10", 200),
		std::make_unique<CommunityCollect>("Title 11", 50),
		std::make_unique<CommunityPerHouseHotel>("Title 12", 40, 50),
		std::make_unique<CommunityCollect>("Title 13", 25),
		std::make_unique<CommunityCollect>("Title 01", 100),
		std::make_unique<CommunityCollect>("Title 02", 50),
		std::make_unique<CommunityCollect>("Title 03", 10),
		std::make_unique<CommunityPay>("Title 04", 50),
		std::make_unique<CommunityFromEach>("Title 05", 10),
		std::make_unique<CommunityCollect>("Title 06", 20),
		std::make_unique<CommunityCollect>("Title 07", 100),
		std::make_unique<CommunityCollect>("Title 08", 100),
		std::make_unique<CommunityPay>("Title 09", 100),
		std::make_unique<CommunityCollect>("Title 10", 200),
		std::make_unique<CommunityCollect>("Title 11", 50),
		std::make_unique<CommunityPerHouseHotel>("Title 12", 40, 50),
		std::make_unique<CommunityCollect>("Title 13", 25),
		std::make_unique<CommunityCollect>("Title 27", 100),
		std::make_unique<CommunityCollect>("Title 28", 100),
		std::make_unique<CommunityCollect>("Title 29", 100),
		std::make_unique<CommunityCollect>("Title 30", 100),
		std::make_unique<CommunityCollect>("Title 31", 100),
		std::make_unique<CommunityCollect>("Title 32", 100),
	};

	// https://en.cppreference.com/cpp/algorithm/random_shuffle
	std::random_device rd;
	std::mt19937 gen(rd());

	std::shuffle(communityChest.begin(), communityChest.end(), gen);
	
}

void Community::resolve(Player *player, Game *game){
	std::cout << "You landed on a Community Chest!\n";
	std::cout << "Let's see what you got...\n\n";

	communityChest[deckPointer % NUM_COMMUNITY]->resolve(player, game);

	deckPointer++;
	return;
}


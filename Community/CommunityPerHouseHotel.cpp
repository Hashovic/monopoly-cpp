#include "CommunityPerHouseHotel.h"
#include "../Player.h"

CommunityPerHouseHotel::CommunityPerHouseHotel(std::string title, std::string desc, int amountHouse, int amountHotel):
	CommunityItem(title, desc), amountHouse(amountHouse), amountHotel(amountHotel){}


void CommunityPerHouseHotel::resolve(Player *player, Game *game){
	return;
}
